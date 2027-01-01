#include "f4_common.h"
#include "NiTransform.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "Setting.h"
#include <type_traits>
#include <string.h>
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <atomic>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x141c95c10
// BSTextureDB::DBTraits::IsReleasable   bstexturedb.cpp:143
namespace f4m_141c95c20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x2c];
    Object3* m38; // +0x38
};

struct Object3
{
    uint8_t pad0[0x34];
    int m34; // +0x34
};

extern __declspec(thread) unsigned char BSTextureDB_bForceRelease;

bool BSTextureDB_DBTraits_IsReleasable(void* __formal, Object* arpTexture)
{
    if (BSTextureDB_bForceRelease == 0 && arpTexture->m0 != 0)
    {
        if (arpTexture->m0->m8 == 1)
        {
            if (!(arpTexture->m0->m38 != 0 && arpTexture->m0->m38->m34 != 1))
            {
                goto L_40;
            }
        }
        return false;
    }
    L_40: ;
    return true;
}
}   // namespace f4m_141c95c20

// @f4 0x141c95d00
// BSTextureDB::NameContext::NameContext   bstexturedb.cpp:26
namespace f4m_141c95d10 {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BSTextureDB_NameContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "textures\\");
	return apThis;
}
}   // namespace f4m_141c95d10

// @f4 0x141c95d40
// BSTextureDB::NameContext::~NameContext   bstexturedb.cpp:28
namespace f4m_141c95d50 {
// Does nothing (an empty override or callback).
void BSTextureDB_NameContext_dtor()
{
}
}   // namespace f4m_141c95d50

// @f4 0x141c95e80
// BSTextureDB::KillSDM   bstexturedb.cpp:216
namespace f4m_141c95e90 {
extern __declspec(thread) uint8_t BSTextureDB_bForceRelease;

// src: reasoned name from the thread-local allocation context override.
struct ScopedAllocationContext {
    uint32_t previous;

    void Enter(uint32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

namespace BSResource {
    class IEntryDB;
    struct EntryBase;
    bool UnregisterDBExtension(uint32_t extensionID, IEntryDB*& database); // src: PC_PDB_2019 0x141b7d3d0

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* entry); // src: PC_PDB_2019 0x141b6e100
    };
}

// src: PC_PDB_2019 0x14036d3e0 for the type, reasoned names for the extension registrations.
namespace BSTextureDB {
    struct ExtensionRegistration {
        uint32_t baseID;
        uint32_t extensionID;
        uint32_t fallbackID;
    };

    struct TextureIDs {
        ExtensionRegistration dds;
        ExtensionRegistration tga;
        ExtensionRegistration bgsm;
    };

    void KillSDM();
}

// src: PC_PDB_2019 0x14036d3e0
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// src: reasoned names from entry queue and cache shutdown.
struct TextureEntryQueue {
    BSResource::EntryBase* head;
    BSResource::EntryBase* tail;
    uint64_t count;

    void BSResource_EntryQueue_Push(BSResource::EntryBase* entry);
};

struct TextureEntryBucketQueue {
    enum { BucketCount = 64 };
    TextureEntryQueue queues[BucketCount];
    uint32_t current;

    TextureEntryQueue& BucketAtOffset(int32_t offset)
    {
        const uint32_t absoluteIndex = current + (BucketCount + offset);
        const uint32_t cycleStart = absoluteIndex & ~(BucketCount - 1u);
        return queues[absoluteIndex ^ cycleStart];
    }
};

struct TextureEntryStore;

struct ReleaseQueuedEntries {
    TextureEntryStore* store;
};

struct FindReleasableEntry {
    bool* found;
    BSResource::EntryBase** entry;
};

class _141c98c00_Lock {
public:
    void WithReadLock_141c98c00(void* callback);
};

void BSResource_EntryBucketQueue_Process(TextureEntryBucketQueue* queue, ReleaseQueuedEntries* callback);

struct TextureEntryStore {
    std::aligned_storage<0x80, 8>::type entryPool;
    _141c98c00_Lock cacheLock;
    std::aligned_storage<0x22578, 8>::type cacheStorage;
    TextureEntryBucketQueue releaseQueue;
};

class TextureEntryDB {
public:
    virtual ~TextureEntryDB();
    virtual void Flush();

    std::aligned_storage<0xf8, 8>::type databaseState;
    TextureEntryStore store;

    void ReleaseEntry(BSResource::EntryBase* entry)
    {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry)) {
            store.releaseQueue.BucketAtOffset(-1).BSResource_EntryQueue_Push(entry);
        }
    }
};

class TextureDBSingletonOwner {
public:
    virtual ~TextureDBSingletonOwner();
};

extern TextureEntryDB* DAT_1458d0800;
extern TextureDBSingletonOwner* DAT_145edb748;
extern TextureDBSingletonOwner* ITextureDB_pHandler;

// src: PC_PDB_2019 0x141c95e90
void BSTextureDB::KillSDM()
{
    ScopedAllocationContext context;
    context.Enter(17);

    BSResource::IEntryDB* pDB;
    BSResource::UnregisterDBExtension(BSTSingletonImplicit<TextureIDs>::QInstance().bgsm.extensionID, pDB);
    BSResource::UnregisterDBExtension(BSTSingletonImplicit<TextureIDs>::QInstance().tga.extensionID, pDB);
    BSResource::UnregisterDBExtension(BSTSingletonImplicit<TextureIDs>::QInstance().dds.extensionID, pDB);

    DAT_1458d0800->Flush();
    TextureEntryDB* database = DAT_1458d0800;
    const uint8_t previousDrainMode = BSTextureDB_bForceRelease;
    BSTextureDB_bForceRelease = 1;
    TextureEntryStore* store = &database->store;
    TextureEntryBucketQueue* releaseQueue = &store->releaseQueue;
    ReleaseQueuedEntries drain = {store};
    size_t passes = TextureEntryBucketQueue::BucketCount;
    do {
        BSResource_EntryBucketQueue_Process(releaseQueue, &drain);
    } while (--passes);
    BSTextureDB_bForceRelease = previousDrainMode;

    bool found;
    BSResource::EntryBase* entry;
    memset(&found, 0, sizeof(found));
    FindReleasableEntry finder = {&found, &entry};
    entry = nullptr;
    DAT_1458d0800->store.cacheLock.WithReadLock_141c98c00(&finder);
    if (entry) {
        DAT_1458d0800->ReleaseEntry(entry);
    }

    if (DAT_1458d0800) {
        DAT_1458d0800->~TextureEntryDB();
        DAT_1458d0800 = nullptr;
    }

    TextureDBSingletonOwner* owner = DAT_145edb748;
    if (owner == ITextureDB_pHandler && owner) {
        ITextureDB_pHandler = nullptr;
    }
    delete owner;

    context.Leave();
}
}   // namespace f4m_141c95e90

// @f4 0x141c96030
// BSTextureDB::Request   bstexturedb.cpp:566
namespace f4m_141c96040 {
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiTexture;

namespace BSResource
{
    enum ErrorCode
    {
        RC_OK = 0,
        RC_NOT_FOUND = 1,
        RC_PENDING = 6
    };

    // The resource-name hash of a file (directory, name and extension).
    struct ID
    {
        ID(const char* apNameText);

        uint32_t uiFile;   // 0x00
        uint32_t uiExt;    // 0x04
        uint32_t uiDir;    // 0x08
    };

    const char* PrepareName(char* apBuffer, unsigned int auiBufferSize, const char* apNameText, const char* apPrefix);

    // A file name made ready for lookup (lower case, with the directory prefix) in a buffer of its own.
    struct PreparedName
    {
        PreparedName(const char* apNameText, const char* apPrefix) { pName = PrepareName(cBuffer, sizeof(cBuffer), apNameText, apPrefix); }

        char cBuffer[260];
        const char* pName;
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args>
    class Entry;

    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        RHandleType& operator=(EntryT* apEntry);

        EntryT* pEntry;
    };

    template <class Traits>
    class EntryDB;

    template <class DBTraitsT>
    class EntryDBBase;
}

namespace BSTextureDB
{
    struct DBTraits
    {
        // How the texture is loaded.
        class ArgsType
        {
        public:
            ArgsType(uint32_t auiLoadLevel, bool abIsCubeMap, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade)
                : uiLoadLevel(auiLoadLevel), bIsCubeMap(abIsCubeMap), bReplicateCubeMap(abReplicateCubeMap), bReserved(false), bIsSRGB(abIsSRGB),
                bAllowDegrade(aAllowDegrade)
            {
            }

            uint32_t uiLoadLevel;      // 0x00
            bool bIsCubeMap;           // 0x04
            bool bReplicateCubeMap;    // 0x05
            bool bReserved;            // 0x06
            bool bIsSRGB;              // 0x07
            bool bAllowDegrade;        // 0x08
        };
    };

    typedef BSResource::EntryDB<DBTraits> DB;
    typedef BSResource::EntryDBTraits<DBTraits, DB> Traits;
    typedef BSResource::Entry<NiPointer<NiTexture>, Traits::CArgs> EntryType;
    typedef BSResource::RHandleType<EntryType, DB> HandleType;

    BSResource::ErrorCode StreamerRequest(HandleType& aResult, const char* apNameText, bool abIsSRGB, unsigned int auiLoadLevel,
        unsigned int auiPriority, bool aAllowDegrade);
    BSResource::ErrorCode Request(const char* apNameText, HandleType& aResult, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel,
        unsigned int auiPriority, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);
}

extern void (*DAT_1436d8c38)();             // called when a request has to wait (PC_PDB_2019: instance)

namespace BSResource
{
    template <>
    class EntryDBBase<EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > >
    {
        friend class EntryDB<BSTextureDB::DBTraits>;

    private:
        ErrorCode Request(const char* apNameText, const ID& arID, BSTextureDB::HandleType& aResult, bool abAllowSearch, unsigned int auiPriority,
            const BSTextureDB::DBTraits::ArgsType& arArgs);
    };

    template <>
    class EntryDB<BSTextureDB::DBTraits>
    {
    public:
        ErrorCode Request(const char* apNameText, BSTextureDB::HandleType& aResult, bool abAllowSearch, unsigned int auiPriority,
            const BSTextureDB::DBTraits::ArgsType& arArgs)
        {
            const ErrorCode eResult = kBase.Request(apNameText, ID(apNameText), aResult, abAllowSearch, auiPriority, arArgs);
            if (eResult == RC_PENDING)
                DAT_1436d8c38();
            return eResult;
        }

        char cStreamData[0x100];
        EntryDBBase<EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > > kBase;   // 0x100
    };
}

extern BSTextureDB::DB* DAT_1458d0800;      // the texture database (PC_PDB_2019: pinstanceS)

// Requests a texture by file name: through the streamer first, then from the texture database.
// src: PC_PDB_2019 0x141c96040
BSResource::ErrorCode BSTextureDB::Request(const char* apNameText, HandleType& aResult, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel,
    unsigned int auiPriority, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade)
{
    if (!apNameText || !*apNameText)
        return BSResource::RC_NOT_FOUND;

    const BSResource::PreparedName ctx(apNameText, "textures\\");
    if (!abIsCubeMap)
        abIsCubeMap = strstr(ctx.pName, "_e.dd") != 0;

    BSResource::ErrorCode eResult = StreamerRequest(aResult, ctx.pName, abIsSRGB, auiLoadLevel, auiPriority, aAllowDegrade);
    if (eResult == BSResource::RC_NOT_FOUND)
    {
        eResult = DAT_1458d0800->Request(ctx.pName, aResult, abAllowSearch, auiPriority,
            DBTraits::ArgsType(auiLoadLevel, abIsCubeMap, abReplicateCubeMap, abIsSRGB, aAllowDegrade));
    }
    if (eResult != BSResource::RC_OK && eResult != BSResource::RC_PENDING)
        aResult = 0;
    return eResult;
}
}   // namespace f4m_141c96040

// @f4 0x141c96370
// BSTextureDB::RequestStreamerPrefetch   bstexturedb.cpp:644
namespace f4m_141c96380 {
void BSTextureDB_StreamerRequest(void* b, void* a, bool f, void* d, void* e, bool g);

void BSTextureDB_RequestStreamerPrefetch(void* a, void* b, void* c, void* d, void* e, bool f, bool g)
{
    BSTextureDB_StreamerRequest(b, a, f, d, e, g);
}
}   // namespace f4m_141c96380

// @f4 0x141c96fa0
// BSTextureDB::GetDBID   bstexturedb.cpp:884
namespace f4m_141c96fb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) throw() {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void decrement() throw() { _InterlockedDecrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() throw() : attempts(0) {}
  void wait() throw() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
const char *PrepareName(char *apBuffer, unsigned int auiBufferSize, const char *apName, const char *apPrefix) throw();
struct FileID {
  unsigned uiFile, uiExt;
  unsigned __int64 Key() const throw() { return ((unsigned __int64)uiExt << 32) | uiFile; }
  bool operator==(const FileID &r) const throw() { return Key() == r.Key(); }
  FileID &operator=(const FileID &r) throw() {
    unsigned __int64 key = r.Key();
    uiFile = (unsigned)key;
    uiExt = (unsigned)(key >> 32);
    return *this;
  }
};
struct ID : FileID {
  unsigned uiDir;
  ID(const char *apName) throw();
  ID &operator=(const ID &r) throw() {
    uiDir = r.uiDir;
    FileID::operator=(r);
    return *this;
  }
  bool operator==(const ID &r) const throw() { return FileID::operator==(r) & (uiDir == r.uiDir); }
};
struct EntryBase {
  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
};
template <class Storage, class Args> struct Entry : EntryBase {};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) throw() {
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
};
namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy;
bool Exists(Cursor &arCursor, const ID &arID) throw();
struct HandlePolicy {
  static void ReleaseReader(Cursor *apPtr) throw();
};
} // namespace SDirectory2
} // namespace BSResource

template <class T, class Policy> class BSTSmartPointer {
public:
  T *pPtr;
  ~BSTSmartPointer() throw() { BSResource::SDirectory2::HandlePolicy::ReleaseReader(pPtr); }
  T &operator*() const throw() { return *pPtr; }
};

namespace BSResource {
namespace SDirectory2 {
BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader() throw();
}
} // namespace BSResource

class NiTexture;
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSTextureDB {
struct DBTraits;
}
namespace BSTextureStreamer {
bool ExistsIn(const BSResource::ID &arID) throw();
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource

extern BSResource::ResourceEntry DAT_1436f10c8;
BSResource::ResourceEntry **BSResource_REntryCache_Search(BSResource::Cache *, const BSResource::ID &, BSResource::ResourceEntry *) throw();

struct TextureDBStandIn {
  char pad[0x180];
  BSResource::Cache kCache;
};
extern TextureDBStandIn *DAT_1458d0800;

namespace BSTextureDB {
// src: PC_PDB_2019 0x141c96fb0
bool GetDBID(const char *apName, BSResource::ID &arResultID) {
  struct {
    char acBuffer[260];
    const char *pName;
  } name;
  name.pName = BSResource::PrepareName(name.acBuffer, 260, apName, "textures\\");
  BSResource::ID nameID(name.pName);
  bool bResult = true;
  if (!BSTextureStreamer::ExistsIn(nameID)) {
    BSResource::Cache *pCache = &DAT_1458d0800->kCache;
    BSSafeSleep spins;
    pCache->AcquireReadCtrl(spins);
    unsigned state = 0x60000000;
    BSResource::ResourceEntry **slot = BSResource_REntryCache_Search(pCache, nameID, &DAT_1436f10c8);
    if (slot) {
      BSResource::ResourceEntry *pEntry = *slot;
      if (pEntry && pEntry != &DAT_1436f10c8 && pEntry->NameID == nameID)
        state = pEntry->Ctrl.value & 0x70000000;
    }
    pCache->Ctrl.decrement();
    if (state == 0x60000000) {
      bool bExists = BSResource::SDirectory2::Exists(*BSResource::SDirectory2::GetReader(), nameID);
      if (!bExists)
        bResult = false;
    }
  }
  if (bResult)
    arResultID = nameID;
  return bResult;
}
} // namespace BSTextureDB
}   // namespace f4m_141c96fb0

// @f4 0x141c97180
// BSTextureDB::ExistsIn   bstexturedb.cpp:181
namespace f4m_141c97190 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) throw() {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void decrement() throw() { _InterlockedDecrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() throw() : attempts(0) {}
  void wait() throw() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
const char *PrepareName(char *apBuffer, unsigned int auiBufferSize, const char *apName, const char *apPrefix) throw();
struct FileID {
  unsigned uiFile, uiExt;
  unsigned __int64 Key() const throw() { return ((unsigned __int64)uiExt << 32) | uiFile; }
  bool operator==(const FileID &r) const throw() { return Key() == r.Key(); }
  FileID &operator=(const FileID &r) throw() {
    unsigned __int64 key = r.Key();
    uiFile = (unsigned)key;
    uiExt = (unsigned)(key >> 32);
    return *this;
  }
};
struct ID : FileID {
  unsigned uiDir;
  ID(const char *apName) throw();
  ID &operator=(const ID &r) throw() {
    uiDir = r.uiDir;
    FileID::operator=(r);
    return *this;
  }
  bool operator==(const ID &r) const throw() { return FileID::operator==(r) & (uiDir == r.uiDir); }
};
struct EntryBase {
  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
};
template <class Storage, class Args> struct Entry : EntryBase {};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) throw() {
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
};
namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy;
bool Exists(Cursor &arCursor, const ID &arID) throw();
struct HandlePolicy {
  static void ReleaseReader(Cursor *apPtr) throw();
};
} // namespace SDirectory2
} // namespace BSResource

template <class T, class Policy> class BSTSmartPointer {
public:
  T *pPtr;
  ~BSTSmartPointer() throw() { BSResource::SDirectory2::HandlePolicy::ReleaseReader(pPtr); }
  T &operator*() const throw() { return *pPtr; }
};

namespace BSResource {
namespace SDirectory2 {
BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader() throw();
}
} // namespace BSResource

class NiTexture;
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSTextureDB {
struct DBTraits;
}
namespace BSTextureStreamer {
bool ExistsIn(const BSResource::ID &arID) throw();
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource

extern BSResource::ResourceEntry DAT_1436f10c8;
BSResource::ResourceEntry **BSResource_REntryCache_Search(BSResource::Cache *, const BSResource::ID &, BSResource::ResourceEntry *) throw();

struct TextureDBStandIn {
  char pad[0x180];
  BSResource::Cache kCache;
};
extern TextureDBStandIn *DAT_1458d0800;

namespace BSTextureDB {
__forceinline bool ExistsInDB(const BSResource::ID &id) throw() {
  BSResource::Cache *pCache = &DAT_1458d0800->kCache;
  BSSafeSleep spins;
  pCache->AcquireReadCtrl(spins);
  unsigned state = 0x60000000;
  BSResource::ResourceEntry **slot = BSResource_REntryCache_Search(pCache, id, &DAT_1436f10c8);
  if (slot) {
    BSResource::ResourceEntry *pEntry = *slot;
    if (pEntry && pEntry != &DAT_1436f10c8 && pEntry->NameID == id)
      state = pEntry->Ctrl.value & 0x70000000;
  }
  pCache->Ctrl.decrement();
  if (state == 0x60000000)
    return BSResource::SDirectory2::Exists(*BSResource::SDirectory2::GetReader(), id);
  return true;
}
// src: PC_PDB_2019 0x141c97190
bool ExistsIn(const char *apNameText) {
  struct {
    char acBuffer[260];
    const char *pName;
  } ctx;
  ctx.pName = BSResource::PrepareName(ctx.acBuffer, 260, apNameText, "textures\\");
  BSResource::ID id(ctx.pName);
  return BSTextureStreamer::ExistsIn(id) || ExistsInDB(id);
}
} // namespace BSTextureDB
}   // namespace f4m_141c97190

// @f4 0x141c97340
// BSTextureDB::ExistsIn   bstexturedb.cpp:174
namespace f4m_141c97350 {
struct Type_1458d0800;
struct Local10;
struct Result2;

struct Member180_Type_1458d0800
{
	char data[0x8];
};

struct Type_1458d0800
{
	char pad00[0x180];
	Member180_Type_1458d0800 k180;
};

struct Local10
{
	unsigned __int64 u0;
};

struct Result2
{
	unsigned __int64 u0;
};

extern Type_1458d0800* DAT_1458d0800;
unsigned char BSTextureStreamer_ExistsIn();
unsigned int BSResource_REntryCache_PollState(void*, unsigned __int64);
Result2* BSResource_SDirectory2_GetReader(void*);
unsigned char BSResource_SDirectory2_Exists(unsigned __int64, unsigned __int64);
void SDirectory2_HandlePolicy_ReleaseReader(unsigned __int64);

unsigned char BSTextureDB_ExistsIn(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	unsigned char r0 = BSTextureStreamer_ExistsIn();
	if (!(unsigned char)r0)
	{
	unsigned int r1 = BSResource_REntryCache_PollState(&DAT_1458d0800->k180, auiArg0);
	if ((unsigned int)r1 == 0x60000000)
	{
	Result2* r2 = BSResource_SDirectory2_GetReader(&kLocal10);
	unsigned char r3 = BSResource_SDirectory2_Exists(r2->u0, auiArg0);
	unsigned int v0 = (unsigned char)r3;
	SDirectory2_HandlePolicy_ReleaseReader(kLocal10.u0);
	if (!(unsigned char)v0)
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace f4m_141c97350

// @f4 0x141c973b0
// BSTextureDB::GetCached   bstexturedb.cpp:899
namespace f4m_141c973c0 {
namespace BSResource {
    struct ID {
        unsigned file;
        unsigned extension;
        unsigned directory;
        unsigned entry;
        ID(const char*);
    };
}

struct _141c9a440_Lock {
    void* BSResource_REntryCache_AcquireIfAvail(const BSResource::ID& id);
};

struct TextureCache_141c973c0 {
    char reserved[0x180];
    _141c9a440_Lock lock;
};

struct Resource_141c973c0;

extern TextureCache_141c973c0* DAT_1458d0800;
extern char* BSResource_PrepareName(char*, unsigned, const char*, const char*);
extern void BSResource_RHandleType_op_assign(Resource_141c973c0** target, Resource_141c973c0* value);

bool BSTextureDB_GetCached(const char* name, Resource_141c973c0** result)
{
    struct { char buf[260]; char* path; } local;
    local.path = BSResource_PrepareName(local.buf, sizeof(local.buf), name, "textures\\");
    TextureCache_141c973c0* cache = DAT_1458d0800;
    Resource_141c973c0* found = (Resource_141c973c0*)cache->lock.BSResource_REntryCache_AcquireIfAvail(BSResource::ID(local.path));
    bool ok = found != 0;
    if (*result == found)
        BSResource_RHandleType_op_assign(result, 0);
    BSResource_RHandleType_op_assign(result, found);
    return ok;
}
}   // namespace f4m_141c973c0

// @f4 0x141c97450
// BSTextureDB::WaitFor   bstexturedb.cpp:526
namespace f4m_141c97460 {
extern "C" bool BSTextureDB_DBTraits_UserWaitForEntry(void* self, int a);
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* self, uint8_t a, int b, void* c);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry(void* a, void* b, void* c);
extern "C" void* DAT_1458d0800;

struct Cls_141c97460 {
    void* unk00;
};

extern "C" int BSTextureDB_WaitFor(Cls_141c97460* self, uint8_t flag)
{
    void* rbx = self->unk00;
    void* rsi = DAT_1458d0800;
    uint8_t bpl = flag;
    int edi = 1;
    if (rbx != nullptr) {
        if (!BSTextureDB_DBTraits_UserWaitForEntry(rbx, 7)) {
            if (!BSResource_EntryDBBaseUtil_WaitForEntry(rbx, bpl, 7, rsi)) {
                BSResource_EntryDBBase_ForceLoadEntry(static_cast<uint8_t*>(rsi) + 0x100, rbx, rsi);
            }
        }
        uint32_t val = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rbx) + 0xc) & 0x70000000U;
        if (val == 0x30000000U || val == 0x40000000U) {
            edi = 0;
        }
    }
    return edi;
}
}   // namespace f4m_141c97460

// @f4 0x141c97500
// BSTextureDB::SetTexture   bstexturedb.cpp:245
namespace f4m_141c97510 {
// src: PC_PDB_2019
// src: PC_PDB_2019
class NiTexture : public NiObject
{
public:
    BSFixedString m_kName;
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    void Assign(T* object)
    {
        T* oldObject = object_;
        if (oldObject != object)
        {
            if (object)
                object->IncRefCount();
            object_ = object;
            if (oldObject)
                oldObject->DecRefCount();
        }
    }

private:
    T* object_;
};

namespace BSTextureDB
{
    // src: PC_PDB_2019
    struct DBTraits;
    void SetTexture(NiTexture* apTexture);
}

namespace BSResource
{
    // src: PC_PDB_2019
    struct ID
    {
        explicit ID(const char* path);

        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };

    // src: PC_PDB_2019
    struct EntryBase
    {
        std::aligned_storage<32, 8>::type entryState;
    };

    // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static void PostDemandEntryAction(EntryBase* entry);
        static bool ReleaseEntryAction(EntryBase* entry);
    };

    // src: PC_PDB_2019
    template <class Resource, class Args>
    class Entry : public EntryBase
    {
    public:
        Resource resource;
    };

    // src: PC_PDB_2019
    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PC_PDB_2019
    struct DAP;

    // src: PC_PDB_2019
    template <class Resource, class Args, class Policy, unsigned int QueueCount>
    struct EntryCacheTraits
    {
        typedef Entry<Resource, Args> EntryType;
    };

    // src: PC_PDB_2019
    template <class Traits>
    class REntryCache
    {
    public:
        typename Traits::EntryType* AcquireFresh(const ID& id);

    private:
        std::aligned_storage<0x22580, 8>::type cacheState;
    };

    // src: PC_PDB_2019
    template <class EntryType>
    class EntryQueue
    {
    public:
        void Push(EntryType* entry);

    private:
        std::aligned_storage<24, 8>::type queueState;
    };

    // src: PC_PDB_2019
    template <class Traits>
    class EntryDB
    {
    public:
        typedef NiPointer<NiTexture> Resource;
        typedef typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs Args;
        typedef Entry<Resource, Args> EntryType;

        void ReleaseEntry(EntryType* entry, unsigned int releaseDelay)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(entry))
            {
                const size_t queueCount = sizeof(releaseQueues) / sizeof(releaseQueues[0]);
                // Q14: Clear the bits that count complete turns of the ring.
                const unsigned int position = releaseQueueIndex + releaseDelay;
                const unsigned int slotMask = static_cast<unsigned int>(queueCount - 1);
                const unsigned int completeTurns = position & ~slotMask;
                releaseQueues[position ^ completeTurns].Push(entry);
            }
        }

        std::aligned_storage<0x180, 8>::type databaseState;
        REntryCache<EntryCacheTraits<Resource, Args, DAP, 64> > cache;
        EntryQueue<EntryType> releaseQueues[64];
        // src: reasoned name for the current position in the release queue ring.
        uint32_t releaseQueueIndex;
    };
}

// src: PC_PDB_2019
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureEntryDB;
extern TextureEntryDB* DAT_1458d0800;

namespace BSResource
{
    // src: PC_PDB_2019
    template <class EntryType, class DB>
    class RHandleType
    {
    public:
        RHandleType() : entry_(nullptr) {}

        void Attach(EntryType* entry)
        {
            if (entry_ != entry)
            {
                Release();
                entry_ = entry;
            }
        }

        void Release()
        {
            if (entry_)
                GetDB()->ReleaseEntry(entry_, 63);
        }

    private:
        static DB* GetDB() { return DAT_1458d0800; }

        EntryType* entry_;
    };
}

// src: PC_PDB_2019 0x141c97510
void BSTextureDB::SetTexture(NiTexture* apTexture)
{
    // Q14: End the texture reference before releasing the entry handle.
    BSResource::RHandleType<TextureEntryDB::EntryType, TextureEntryDB> handle;
    NiTexture* texture = apTexture;
    if (texture)
        texture->IncRefCount();

    const char* name = apTexture->m_kName.QString();
    TextureEntryDB* db = DAT_1458d0800;
    TextureEntryDB::EntryType* entry = db->cache.AcquireFresh(BSResource::ID(name));
    handle.Attach(entry);

    entry->resource.Assign(texture);
    BSResource::EntryDBBaseUtil::PostDemandEntryAction(entry);

    if (texture)
        texture->DecRefCount();

    handle.Release();
}
}   // namespace f4m_141c97510

// @f4 0x141c977f0
// BSTextureDB::GetTexture   bstexturedb.cpp:272
namespace f4m_141c97800 {
class Counted_141c97800 {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;  // 08
};

// src: reasoned; releases the held reference (a smart-pointer reset) and returns false. Name unknown.
bool BSTextureDB_GetTexture(void* unused, Counted_141c97800** pointer)
{
    Counted_141c97800* object = *pointer;
    if (object) {
        *pointer = 0;
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
    return false;
}
}   // namespace f4m_141c97800

// @f4 0x141c97830
// BSTextureDB::PurgeUnusedTextures   bstexturedb.cpp:282
namespace f4m_141c97840 {
extern void* DAT_1458d0800;

void BSResource_EntryDB_FlushReleases(void*, uint32_t);

void BSTextureDB_PurgeUnusedTextures(uint8_t value)
{
    BSResource_EntryDB_FlushReleases(DAT_1458d0800, value);
}
}   // namespace f4m_141c97840

// @f4 0x141c97850
// BSTextureDB::CacheClear   bstexturedb.cpp:288
namespace f4m_141c97860 {
extern __declspec(thread) uint8_t BSTextureDB_bForceRelease;
extern char* DAT_1458d0800;

void BSResource_EntryBucketQueue_Process(void* target, char** source);

void BSTextureDB_CacheClear(uint8_t flag)
{
    uint8_t saved = BSTextureDB_bForceRelease;
    BSTextureDB_bForceRelease = flag;
    char* arg = DAT_1458d0800 + 0x100;
    void* target = arg + 0x22600;
    for (int i = 0; i < 0x40; ++i)
        BSResource_EntryBucketQueue_Process(target, &arg);
    BSTextureDB_bForceRelease = saved;
}
}   // namespace f4m_141c97860

// @f4 0x141c97900
// BSTextureDB::IsNameCubeMap   bstexturedb.cpp:77
namespace f4m_141c97910 {
extern "C" __declspec(dllimport) const char* __cdecl strstr(const char* text, const char* pattern);

// src: a string in the executable ("_e.dd"); true when the name contains it. Name unknown.
bool BSTextureDB_IsNameCubeMap(const char* name)
{
    return strstr(name, "_e.dd") != 0;
}
}   // namespace f4m_141c97910

// @f4 0x141c97930
// BSTextureDB::CreateNullTexture   bstexturedb.cpp:498
namespace f4m_141c97940 {
struct Object_141c97940;
struct Object2_141c97940;
struct Object3_141c97940;

struct Object_141c97940
{
    Object3_141c97940* m0; 
};

struct Object2_141c97940
{
    uint8_t pad0[0x8];
    int m8; 
};

struct Object3_141c97940
{
    virtual void unk0();
    virtual void* unk8();
    int m8; 
};


void* BSFixedString_ctor(void*, void*);
void* BSFixedString_dtor(void*);
Object2_141c97940* NiTexture_Create(void*, int, unsigned char);
void* BSTextureDB_SetTexture(void*);

int BSTextureDB_CreateNullTexture(void* apArg1, Object_141c97940* apArg2)
{
    __int64 tmp;
    void* result = BSFixedString_ctor(&tmp + 1, apArg1);
    Object2_141c97940* result2 = (Object2_141c97940*)(NiTexture_Create(result, 0, 1));
    if ((void*)apArg2->m0 != (void*)result2)
    {
        Object3_141c97940* value4 = apArg2->m0;
        if (result2 != 0)
        {
            void* value3 = apArg2->m0;
            _InterlockedIncrement((long*)&result2->m8);
            value4 = (Object3_141c97940*)value3;
        }
        apArg2->m0 = (Object3_141c97940*)result2;
        if (value4 != 0)
        {
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->unk8();
            }
        }
    }
    BSFixedString_dtor(&tmp + 1);
    if (apArg2->m0 != 0)
    {
        BSTextureDB_SetTexture(apArg2->m0);
        return 0;
    }
    return 1;
}
}   // namespace f4m_141c97940

// @f4 0x141c979b0
// BSTextureDB::GetTextureFromHandle   bstexturedb.cpp:514
namespace f4m_141c979c0 {
// src: PC_PDB_2019 0x141c979c0 (declaration types; members are read and written at byte offsets)

struct Vol141c979c0_c_uint32_t
{
    uint8_t pad0[0xc];
    uint32_t volatile f;
};

void BSTextureDB_GetTextureFromHandle(uint8_t* a0, uint8_t* a1)
{
    uint64_t v0;
    uint64_t t0;
    int32_t r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    t0 = *(uint64_t*)(a0);
    if ((t0 != (uint64_t)0)) {
        *(uint64_t*)(a0) = (uint64_t)0;
        r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((r1 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))(t0);
        }
    }
    if ((*(uint64_t*)(a1) != (uint64_t)0)) {
        uint32_t tt = ((Vol141c979c0_c_uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1)))->f & 0x70000000;
        if (((tt - 0x30000000) & 0xefffffff) == 0) {
            t2 = *(uint64_t*)(a1);
            t3 = *(uint64_t*)(a0);
            t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x20);
            if ((t3 != t4)) {
                if ((t4 != (uint64_t)0)) {
                    _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
                    v0 = t4;
                } else {
                    v0 = (uint64_t)0;
                }
                *(uint64_t*)(a0) = v0;
                if ((t3 != (uint64_t)0)) {
                    r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
                    if ((r5 == 0)) {
                        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))(t3);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_141c979c0

// @f4 0x141c97a40
// BSTextureDB::QueuedHandles::QueuedHandles   bstexturedb.cpp:367
namespace f4m_141c97a50 {
// BSTextureDB::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSTextureDB_QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BSTextureDB::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const DAT_142e2ded8[];
extern const void* const DAT_142e2df90[];
extern const void* const DAT_142e2dfb8[];
extern const void* const DAT_142e2e070[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor(BSTextureDB_QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSTextureDB::QueuedHandles (BSQueuedResourceCollection constructor inlined)
BSTextureDB_QueuedHandles* ConstructBSTextureDB_QueuedHandles(BSTextureDB_QueuedHandles* handles, void* arg1, void* arg2)
{
    BSQueuedResourceCollectionBase_ctor(handles, arg1, arg2, false);
    handles->vtable = DAT_142e2ded8;
    handles->postFlushNotifyVtable = DAT_142e2df90;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142e2dfb8;
    handles->postFlushNotifyVtable = DAT_142e2e070;
    return handles;
}
}   // namespace f4m_141c97a50

// @f4 0x141c97ab0
// BSTextureDB::QueuedHandles::~QueuedHandles   bstexturedb.cpp:370
namespace f4m_141c97ac0 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSTextureDB::QueuedHandles
extern void* DAT_142e2dfb8[];
extern void* DAT_142e2e070[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSTextureDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142e2dfb8;
        LockBase::vtable = DAT_142e2e070;
    }
    HandleArray handles;
};

void BSTextureDB_QueuedHandles_dtor(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace f4m_141c97ac0

// @f4 0x141c98160
// BSTextureDB::QueuedHandles::GetDescription   bstexturedb.cpp:453
namespace f4m_141c98170 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// A task queue whose queued count sits at +0xc0.  src: STRING "Queued %u queued Textures."
struct TextureQueue {
    char unknown000[0xc0];
    unsigned int queuedCount;

    bool BSTextureDB_QueuedHandles_GetDescription(char* buffer, unsigned int bufferSize);
};

// Writes the queue's status line.
bool TextureQueue::BSTextureDB_QueuedHandles_GetDescription(char* buffer, unsigned int bufferSize)
{
    FormatTextBuffer(buffer, bufferSize, "Queued %u queued Textures.", queuedCount);
    return true;
}
}   // namespace f4m_141c98170

// @f4 0x141c98190
// BSTextureDB::QueuedHandles::DoOnRequeue   bstexturedb.cpp:458
namespace f4m_141c981a0 {
void BSQueuedResourceCollection_ProcessBusyHandles(void* apThis, int* apValue);

void BSTextureDB_QueuedHandles_DoOnRequeue(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	BSQueuedResourceCollection_ProcessBusyHandles(apThis, &iValue);
}
}   // namespace f4m_141c981a0

// @f4 0x141c981b0
// BSTextureDB::QueuedHandles::OnErrorImpl   bstexturedb.cpp:446
namespace f4m_141c981c0 {
// Does nothing (an empty override or callback).
void BSTextureDB_QueuedHandles_OnErrorImpl()
{
}
}   // namespace f4m_141c981c0

// @f4 0x141c981c0
// BSTextureDB::QueuedHandles::TryCompleteTask   bstexturedb.cpp:486
namespace f4m_141c981d0 {
void BSQueuedResourceCollectionBase_RunRequeueOrPoll();

void BSTextureDB_QueuedHandles_TryCompleteTask(void)
{
    BSQueuedResourceCollectionBase_RunRequeueOrPoll();
    return;
}
}   // namespace f4m_141c981d0

// @f4 0x141c981d0
// BSTextureDB::InitNullTextures   bstexturedb.cpp:165
namespace f4m_141c981e0 {
struct BSFixedString_141c981e0
{
    const char* data;
};

struct BSResourceID_141c981e0
{
    uint64_t unk00;
    uint64_t unk08;
};

extern const char DAT_142e2e0b8[];
extern const char DAT_142c4bb83[];
extern const char DAT_142e2e0c8[];

BSFixedString_141c981e0* BSFixedString_ctor(BSFixedString_141c981e0* result, const char* text);
BSResourceID_141c981e0* BSResource_ID_ctor(BSResourceID_141c981e0* result, const char* text);
void BSResource_ReplicateAt(BSFixedString_141c981e0* stream, BSResourceID_141c981e0* id, bool recursive, int flags);
void BSFixedString_dtor(BSFixedString_141c981e0* value);

void BSTextureDB_InitNullTextures()
{
    BSFixedString_141c981e0 stream;
    BSFixedString_ctor(&stream, DAT_142e2e0b8);

    BSResourceID_141c981e0 id;
    BSResourceID_141c981e0* idPtr = BSResource_ID_ctor(&id, DAT_142c4bb83);
    BSResource_ReplicateAt(&stream, idPtr, true, 0);

    idPtr = BSResource_ID_ctor(&id, DAT_142e2e0c8);
    BSResource_ReplicateAt(&stream, idPtr, true, 0);

    BSFixedString_dtor(&stream);
}
}   // namespace f4m_141c981e0

// @f4 0x141c98250
// BSTextureDB::StreamerRequestHelper   bstexturedb.cpp:314
namespace f4m_141c98260 {
// src: PC_PDB_2019 0x141c98260 (function name)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

extern "C" __declspec(dllimport) unsigned long Sleep(unsigned long dwMilliseconds);

class NiTexture;

class NiTexture : public NiRefObject
{
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor and the assignments)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* previous = m_pObject;
        if (previous != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (previous) previous->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr) { return *this = arPtr.m_pObject; }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BSTextureDB
{
    struct DBTraits
    {
        class ArgsType
        {
        public:
            ArgsType(unsigned int auiLoadLevel, bool abIsCubeMap, bool abReplicateCubeMap, bool abIsDDX, bool abIsSRGB,
                     bool aAllowDegrade)
                : uiLoadLevel(auiLoadLevel), bIsCubeMap(abIsCubeMap), bReplicateCubeMap(abReplicateCubeMap),
                  bIsDDX(abIsDDX), bIsSRGB(abIsSRGB), AllowDegrade(aAllowDegrade)
            {
            }

            unsigned int uiLoadLevel;   // 00
            bool bIsCubeMap;            // 04
            bool bReplicateCubeMap;     // 05
            bool bIsDDX;                // 06
            bool bIsSRGB;               // 07
            bool AllowDegrade;          // 08
            unsigned char unknown009[0x3];
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    struct FileID
    {
        FileID(const char* apPath);
        FileID(const FileID& aRhs);
        FileID(unsigned int auiFile, unsigned int auiExt);
        FileID();
        const FileID& operator=(const FileID& aRhs);

        unsigned int uiFile;    // 00
        unsigned int uiExt;     // 04
    };

    struct ID : public FileID
    {
        ID(const char* apDir, const char* apFile);
        ID(const char* apPath);
        ID(const ID& aRhs);
        ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt);
        ID();
        const ID& operator=(const ID& aRhs);

        unsigned int uiDir;     // 08
    };

    struct DAP
    {
        static void* Allocate(unsigned int auiSize);
        static void Deallocate(void* apBlock);
    };

    template <class T>
    struct BSTAtomicValue
    {
        T Value;   // 00
    };

    class Stream;
    struct BSTSmartPointerIntrusiveRefCount
    {
        static void Release(Stream* apPtr);
    };

    template <class T, class TPolicy>
    class BSTSmartPointer
    {
    public:
        ~BSTSmartPointer() { TPolicy::Release(pPtr); }

        T* GetPtr() const { return pPtr; }
        T& operator*() const { return *pPtr; }
        T* operator->() const { return pPtr; }

        T* pPtr;    // 00
    };

    struct EntryBase
    {
        ID NameID;                                              // 00
        BSTAtomicValue<volatile unsigned int> Ctrl;                      // 0c
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> pStream;    // 10
    };

    struct Location;

    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            RA_NONE = 0,
            RA_LOAD = 1
        };

        static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
        static bool ReleaseEntryAction(EntryBase* apEntry);
        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& arResult, unsigned int aPriority) const;

        Location* pRootLocation;                    // 00
        unsigned int ResourcePriorityBase;          // 08
        bool bAllowDeadLoadSkipping;                // 0c
        unsigned char unknown00d[0x3];
    };

    template <class T> class EntryDB;

    template <class T0, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
            typename T0::ArgsType UserArgs;     // 00
            BSFixedString NameText;             // 10
        };
    };

    template <class T0, class TArgs>
    class Entry : public EntryBase
    {
    public:
        Entry<T0, TArgs>* pNext;   // 18
        T0 Data;                // 20
        unsigned int UserFlags; // 28
    };

    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        RHandleType& operator=(TEntry* apEntry);
        TEntry* GetPtr() const { return pEntry; }

        TEntry* pEntry;         // 00
    };

    template <class T0, class TArgs, class TPolicy, unsigned int I0>
    struct EntryCacheTraits
    {
        typedef Entry<T0, TArgs> EntryType;
    };

    template <class TTraits>
    class REntryCache
    {
    public:
        template <class TFunctor>
        typename TTraits::EntryType* Acquire(const ID& arID, const TFunctor& arFunctor);
        typename TTraits::EntryType* AcquireIfExist(const ID& arID);
        typename TTraits::EntryType* AcquireIfAvail(const ID& arID);

        unsigned char unknown000[0x80];
    };

    template <class TEntry>
    struct EntryQueue
    {
        void Push(TEntry* apEntry);

        unsigned char unknown000[0x8];  // 00 (the lock)
        TEntry* pHead;                  // 08
        TEntry** ppTail;                // 10
    };

    template <class TEntry, unsigned int I0>
    struct EntryBucketQueue
    {
        void Push(TEntry* apEntry) { Buckets[(uiStep + I0 - 1) & (I0 - 1)].Push(apEntry); }

        EntryQueue<TEntry> Buckets[I0];     // 000
        volatile unsigned int uiStep;       // 600
    };

    template <class T0>
    struct EntryDBBase;

    template <>
    struct EntryDBBase<EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > >
        : public EntryDBBaseUtil
    {
        ErrorCode QueueToStreamer(const char* apNameText,
                                  Entry<NiPointer<NiTexture>,
                                        typename EntryDBTraits<BSTextureDB::DBTraits,
                                                               EntryDB<BSTextureDB::DBTraits> >::CArgs>* apEntry,
                                  unsigned int aPriority, const BSTextureDB::DBTraits::ArgsType& arUserArgs);

        unsigned char unknown010[0x70];
        REntryCache<EntryCacheTraits<NiPointer<NiTexture>,
                                     typename EntryDBTraits<BSTextureDB::DBTraits,
                                                            EntryDB<BSTextureDB::DBTraits> >::CArgs,
                                     DAP, 64> > ECache; // 80
        unsigned char unknown100[0x22500];
        EntryBucketQueue<Entry<NiPointer<NiTexture>,
                               typename EntryDBTraits<BSTextureDB::DBTraits,
                                                      EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                         64> ReleaseQueue;  // 22600
        unsigned char unknown22c08[0x78];
    };

    struct EntryDBBaseGap
    {
        unsigned char unknown000[0x100];
    };

    template <class T0>
    class EntryDB : public EntryDBBaseGap,
                    public EntryDBBase<EntryDBTraits<T0, EntryDB<T0> > >
    {
        unsigned char unknown22d80[0x80];
    };

    typedef Entry<NiPointer<NiTexture>,
                  typename EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;
    typedef RHandleType<TextureEntry, EntryDB<BSTextureDB::DBTraits> > TextureHandle;
}

// src: PDB 1.10.155 (the singleton pointer the code loads the texture database through; the shared map has no
// name for it, so it is read through its placeholder)
extern BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

// BSResource_REntryCache_NoOpFunctor (src: PDB 1.10.155, the cache's NoOpFunctor; the shared map has no name for it): the functor
// passed to Acquire
void BSResource_REntryCache_NoOpFunctor(const BSResource::TextureEntry& arEntry);

namespace BSGraphics
{
    struct TextureHeader
    {
        union
        {
            unsigned __int64 ui64;

            struct
            {
                unsigned short uiHeight;    // 00
                unsigned short uiWidth;     // 02
                unsigned char uiMipCount;   // 04
                unsigned char uiFormat;     // 05
                unsigned char uiFlags;      // 06
                unsigned char uiTilemode;   // 07
            };
        };
    };
}

namespace BSTextureStreamer
{
    struct TextureDescHeader
    {
        BSResource::ID ID;                  // 00
        unsigned char ucDataFileIndex;      // 0c
        unsigned char ucChunkCount;         // 0d
        unsigned short usChunkOffset;       // 0e
    };

    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;  // 00
        unsigned int uiSize;                // 08
        unsigned int uiUncompressedSize;    // 0c
        unsigned short usMipFirst;          // 10
        unsigned short usMipLast;           // 12
        unsigned int uiPadding;             // 14
    };

    template <class T0>
    struct NativeDesc : public TextureDescHeader
    {
        const BSResource::ID& QKey() const { return ID; }

        T0 Info;                    // 10
        ChunkDesc ChunkA[4];        // 18
        BSFixedString StreamName;   // 78
    };

    bool RequestLoadForHandle(const BSResource::TextureHandle& arHandle, const char* apName,
                              const NativeDesc<BSGraphics::TextureHeader>& arDesc, bool abForceSRGB,
                              unsigned int auiMinLOD, unsigned int auiPriority, bool aAllowDegrade);
}

// src: PC_PDB_2019 0x141c98260
namespace BSTextureDB
{
BSResource::ErrorCode StreamerRequestHelper(BSResource::TextureHandle& arHandle,
                                                         const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arDesc,
                                                         const char* apName, bool abForceSRGB, unsigned int auiMinLOD,
                                                         unsigned int auiPriority, bool aAllowDegrade)
{
    BSResource::ErrorCode eResult = BSResource::EC_UNSUPPORTED;
    BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs, BSResource::DAP, 64> >& rCache = DAT_1458d0800->ECache;   // Q14: the entry cache, kept for the bytes (the PDB lists no such local)
    BSResource::TextureEntry* pEntry = rCache.Acquire(arDesc.QKey(), BSResource_REntryCache_NoOpFunctor);
    if (pEntry)
    {
        if (arHandle.pEntry == pEntry) arHandle = 0;
        eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry);
    }
    arHandle = pEntry;
    if (eResult == BSResource::EC_NOT_EXIST)
    {
        unsigned int uiWaitCount = 0;
        while (!BSTextureStreamer::RequestLoadForHandle(arHandle, apName, arDesc, abForceSRGB, auiMinLOD, auiPriority,
                                                        aAllowDegrade))
        {
            if (uiWaitCount < 10000)
            {
                ++uiWaitCount;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        return BSResource::EC_BUSY;
    }
    return eResult;
}
}
}   // namespace f4m_141c98260

// @f4 0x141c98380
// BSTextureDB::StreamerRequest   bstexturedb.cpp:337
namespace f4m_141c98390 {
extern "C" void* BSFixedString_ctor_2(void*);
extern "C" void* BSFixedString_dtor(void*);
extern "C" void* BSResource_ID_ctor(void*, const char*);
extern "C" int BSTextureDB_StreamerRequestHelper(void*, void*, void*, unsigned char, uint32_t, uint32_t, unsigned char);
extern "C" void BSTextureStreamer_ChunkDesc_ctor(void*);
extern "C" void BSTextureStreamer_ChunkDesc_dtor(void*);
extern "C" void BSTextureStreamer_TextureDescHeader_ctor(void*, uint32_t, unsigned char, uint32_t);
extern "C" void BSTextureStreamer_TextureDescHeader_dtor(void*);
extern "C" unsigned char BSTextureStreamer_GetDesc(void*, void*);

struct IDBuffer { uint8_t data[0x10]; };
struct DescBuffer {
    uint8_t pad0[0xe];
    uint16_t format;
    uint64_t chunkListHead;
    uint8_t chunks[0x60];
};
struct FixedStringBuffer { uint8_t data[8]; };
struct Locals {
    IDBuffer id;
    DescBuffer desc;
    FixedStringBuffer fixedString;
};

int BSTextureDB_StreamerRequest(void* handle, const char* path, unsigned char flag, uint32_t arg4, uint32_t arg5, unsigned char lastFlag)
{
    Locals locals;
    BSTextureStreamer_TextureDescHeader_ctor(&locals.desc, 0, flag, arg4);
    locals.desc.chunkListHead = 0;
    int count = 3;
    int index = count;
    uint8_t* chunk = locals.desc.chunks;
    do { BSTextureStreamer_ChunkDesc_ctor(chunk); chunk += 0x18; --index; } while (index >= 0);
    BSFixedString_ctor_2(&locals.fixedString);
    uint16_t format = 0x18;
    locals.desc.format = format;
    int result = (int)format - 0x17;
    void* id = BSResource_ID_ctor(&locals.id, path);
    if (BSTextureStreamer_GetDesc(id, &locals.desc) != 0)
        result = BSTextureDB_StreamerRequestHelper(handle, &locals.desc, (void *)(path), flag, arg4, arg5, lastFlag);
    BSFixedString_dtor(&locals.fixedString);
    uint8_t* tail = (uint8_t*)&locals.fixedString;
    do { tail -= 0x18; BSTextureStreamer_ChunkDesc_dtor(tail); --count; } while (count >= 0);
    BSTextureStreamer_TextureDescHeader_dtor(&locals.desc);
    return result;
}
}   // namespace f4m_141c98390

// @f4 0x141c985e0
// <lambda_0084b712d22f7918840185656ddc6a88>::operator()   bstexturedb.cpp:460
namespace f4m_141c985f0 {
uint64_t BSTextureStreamer_ExistsIn(uint64_t);
uint64_t BSResource_Streamer_RescheduleEntry(uint64_t, uint64_t, uint32_t);
uint64_t BSTextureStreamer_EscalateHandle(uint64_t);
uint64_t BSTextureStreamer_WaitForStreamedHandle(uint64_t);

extern uint64_t DAT_1458d0800;

uint8_t lambda_0084b712_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = BSTextureStreamer_ExistsIn(value1);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1);
        if (!(value3 != 0)) {
            const uint64_t callResult2 = BSTextureStreamer_WaitForStreamedHandle(arg2);
            return 1;
        }
        const uint64_t callResult2 = BSTextureStreamer_EscalateHandle(arg2);
        return 0;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value3 == 0)) {
        const uint64_t value4 = DAT_1458d0800;
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint64_t callResult2 = BSResource_Streamer_RescheduleEntry((value4 + 0x200), value3, value5);
        return 0;
    }
    return 0;
}
}   // namespace f4m_141c985f0

// @f4 0x141c98670
// <lambda_29a6501fae908e6cf28bdbdf3984a509>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141c98680 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_29a6501f_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141c98680

// @f4 0x141c98730
// <lambda_abd14c5270b10e4feb50b994dc204c0d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141c98740 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_abd14c52_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141c98740

// @f4 0x141c98750
// <lambda_abd14c5270b10e4feb50b994dc204c0d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141c98760 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_abd14c52(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_141c98760

// @f4 0x141c987a0
// <lambda_f4e3275e721e200e652a294ae60356a2>::operator()   bsresourceentrydb.h:1147
namespace f4m_141c987b0 {
void BSResource_RHandleType_op_assign(void* target, void* value);

// src: reasoned
struct Forwarder_141c987b0
{
    int32_t lambda_f4e3275e_op_call(void* unused, void* value);

    uint64_t unk00;
    void*    target; // 0x08
};

// Passes the value on to the target. Always succeeds.
int32_t Forwarder_141c987b0::lambda_f4e3275e_op_call(void* unused, void* value)
{
    BSResource_RHandleType_op_assign(target, value);
    return 1;
}
}   // namespace f4m_141c987b0

// @f4 0x141c987c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:415
namespace f4m_141c987d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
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
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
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
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class NiTexture;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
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
class lambda_e172693833dabca52a34d69e587c0514 {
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

// src: PC_PDB_2019 0x141c987d0
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_e172693833dabca52a34d69e587c0514>(
    const ID &arID, const lambda_e172693833dabca52a34d69e587c0514 &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search(this, arID, &DAT_1436f10c8);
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
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436f10c8)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_141c987d0

// @f4 0x141c98b70
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::CachedForEach<BSTextureDB::`anonymous namespace'::OnShutdownFunctor>   bsresourceentrydb.h:1143
namespace f4m_141c98b80 {
struct EntryNode_141c98b80 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_141c98b80* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_141c98b80* apEntry);

struct QueueSlot_141c98b80 {
    EntryNode_141c98b80* pHead;
    EntryNode_141c98b80** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_141c98b80* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_141c98b80 {
    QueueSlot_141c98b80 Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_141c98b80* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_141c98b80 {
    uint64_t aHeader[17632];
    BucketQueue_141c98b80 ReleaseQueue;

    void Release(EntryNode_141c98b80* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_141c98b80* DAT_1458d0800;

struct LockCtx_141c98b80 {
    void* pArg;
    EntryNode_141c98b80** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach(void* apLock, LockCtx_141c98b80* apCtx);

struct CacheOwner_141c98b80 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x141c98b80
void CacheOwner_141c98b80::CachedForEach(void* apArg) {
    EntryNode_141c98b80* pEntry = 0;
    LockCtx_141c98b80 ctx;
    ctx.pArg = apArg;
    ctx.ppOutEntry = &pEntry;
    BSResource_REntryCache_ForEach(&uiLock, &ctx);
    if (pEntry) {
        DAT_1458d0800->Release(pEntry);
    }
}
}   // namespace f4m_141c98b80

// @f4 0x141c98bf0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::For   bsresourceentrycache.h:388
namespace f4m_141c98c00 {
struct _141c98c00_VolInt {
    volatile long v;
    _141c98c00_VolInt() {}
    explicit _141c98c00_VolInt(long x) : v(x) {}
};

static __forceinline long _141c98c00_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c98c00_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl(_141c98c00_Lock* self, void* arg);
}


struct _141c98c00_Lock {
    _141c98c00_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c98c00_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c98c00_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c98c00(void* arg);
};


void _141c98c00_Lock::WithReadLock_141c98c00(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c98c00

// @f4 0x141c98ca0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::For   bsresourceentrycache.h:218
namespace f4m_141c98cb0 {
struct StreamedResource141c98cb0 {
    char pad00[0xc];
    volatile uint32_t stateFlags;
};

struct ResourceSlotTable141c98cb0 {
    void* unk00;
    StreamedResource141c98cb0** slots;
    uint32_t slotCount;

    void CopyLoadedResources(ResourceSlotTable141c98cb0* target);
};

inline uint32_t AtomicCompareExchange141c98cb0(volatile uint32_t* dest, volatile uint32_t exchange, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)dest, exchange, comparand);
}

extern StreamedResource141c98cb0 DAT_1436f10c8;
extern void BSResource_RHandleType_op_assign(StreamedResource141c98cb0** dest, StreamedResource141c98cb0* resource);

// src: reasoned name
void ResourceSlotTable141c98cb0::CopyLoadedResources(ResourceSlotTable141c98cb0* target)
{
    for (uint32_t i = 0; i < slotCount; ++i) {
        StreamedResource141c98cb0* resource = slots[i];
        if (resource && resource != &DAT_1436f10c8) {
            StreamedResource141c98cb0* acquired = 0;
            uint32_t flags = resource->stateFlags;
            uint32_t state = flags & 0x70000000;
            while (state == 0x30000000 || state == 0x40000000) {
                uint32_t prev = AtomicCompareExchange141c98cb0(&resource->stateFlags, flags + 1, flags);
                if (prev == flags)
                    acquired = resource;
                flags = prev;
                state = prev & 0x70000000;
                if (acquired)
                    break;
            }
            if (acquired)
                BSResource_RHandleType_op_assign(target->slots, slots[i]);
        }
    }
}
}   // namespace f4m_141c98cb0

// @f4 0x141c98d70
// BSResource::EntryBucketQueue<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,64>::Process<<lambda_592d2cd0d9   bsresourceentryqueue.h:275
namespace f4m_141c98d80 {
struct PoolNode {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    PoolNode* next;
};

struct PoolBucket {
    uint32_t lock;
    uint32_t field_04;
    PoolNode* head;
    PoolNode** tail;

    bool PopHead(PoolNode*& node) {
        PoolNode* first = head;
        if (first == 0) {
            return false;
        }
        node = first;
        head = first->next;
        first->next = 0;
        return true;
    }
};

struct BucketPool {
    PoolBucket buckets[64];
    uint32_t cursor;
};

struct PoolOwner {
    void* target;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);
void BSResource_EntryDBBase_ReleaseEntry(void* target, PoolNode* node, uint32_t index);

// Takes the next bucket in round-robin order, then drains its list one node at a time.
void BSResource_EntryBucketQueue_Process(BucketPool* pool, PoolOwner* owner) {
    uint32_t index;
    do {
        index = pool->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&pool->cursor), (index + 1) & 0x3f, index) != index);

    PoolBucket* bucket = &pool->buckets[index];
    PoolNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&bucket->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();

        bool popped = bucket->PopHead(node);
        if (popped && bucket->head == 0) {
            bucket->tail = &bucket->head;
        }

        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&bucket->lock), 0);

        if (!popped) {
            break;
        }
        BSResource_EntryDBBase_ReleaseEntry(owner->target, node, index);
    }
}
}   // namespace f4m_141c98d80

// @f4 0x141c98e60
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::ProcessBusyHandles<<lambda_0084b712d22f7918840185656ddc6a88> >   bsqueuedresourcecollection.h:192
namespace f4m_141c98e70 {
namespace BSResource
{
    // src: reasoned (BSResource::ID: file, extension and directory hashes)
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };

    // The resource entry a handle points to. Its control word is shared with the streaming threads (an atomic
    // value, hence volatile); bits 28-30 are the load state.
    struct Entry_141c98e70
    {
        ID kName;                       // 0x00
        volatile unsigned int uiCtrl;   // 0x0c
    };

    // src: map BSResource::Streamer<...BSTextureDB...,1024>::RescheduleEntry
    struct Streamer_141c98e70
    {
        void BSResource_Streamer_RescheduleEntry(Entry_141c98e70* apEntry, unsigned int auiPriority);
    };

    // src: map BSResource::EntryDB<BSTextureDB::DBTraits> (only its streamer is used here)
    struct EntryDB_141c98e70
    {
        unsigned char unk000[0x200];
        Streamer_141c98e70 kStreamer;   // 0x200
    };
}

namespace BSTextureStreamer
{
    bool ExistsIn(const BSResource::ID& arID);
}

// src: data name BSResource::EntryDB<BSTextureDB::DBTraits>::pinstanceS
extern BSResource::EntryDB_141c98e70* DAT_1458d0800;

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry
struct HandleEntry_141c98e70
{
    BSResource::Entry_141c98e70* pHandle;  // 0x00 (RHandleType)
    unsigned __int64 uiUnk08;              // 0x08
    unsigned int uiNext;                   // 0x10
    unsigned int uiUnk14;                  // 0x14
};

// src: map BSTextureStreamer::EscalateHandle (two overloads)
void BSTextureStreamer_WaitForStreamedHandle(HandleEntry_141c98e70& arHandle);
void BSTextureStreamer_EscalateHandle(HandleEntry_141c98e70& arHandle);

// src: PC_PDB_2019 BSTSmallArray<HandleEntry,2>: the top bit of the size word marks the inline buffer
struct HandleArray_141c98e70
{
    unsigned int uiSize;  // 0x00
    unsigned int uiPad;   // 0x04
    union
    {
        HandleEntry_141c98e70* pHeapData;   // 0x08
        HandleEntry_141c98e70 kLocal[2];    // 0x08
    };
    unsigned int uiCount;  // 0x38

    HandleEntry_141c98e70* GetData() { return (uiSize & 0x80000000) ? kLocal : pHeapData; }
    HandleEntry_141c98e70& operator[](unsigned int auiIndex) { return GetData()[auiIndex]; }
};

// The texture database's reschedule lambda (captures the priority by value).
struct lambda_0084b712d22f7918840185656ddc6a88
{
    unsigned int uiPriority;

    bool operator()(HandleEntry_141c98e70& arEntry) const
    {
        bool bKeep = true;
        if (BSTextureStreamer::ExistsIn(arEntry.pHandle->kName))
        {
            if (uiPriority == 0)
            {
                BSTextureStreamer_WaitForStreamedHandle(arEntry);
                bKeep = false;
            }
            else
                BSTextureStreamer_EscalateHandle(arEntry);
        }
        else if (arEntry.pHandle)
            DAT_1458d0800->kStreamer.BSResource_Streamer_RescheduleEntry(arEntry.pHandle, uiPriority);
        return bKeep;
    }
};

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2> (208 bytes)
class BSQueuedResourceCollection_141c98e70
{
public:
    unsigned int BSQueuedResourceCollection_ProcessBusyHandles(const lambda_0084b712d22f7918840185656ddc6a88& aFunctor);

private:
    static bool IsBusy(const HandleEntry_141c98e70& arEntry)
    {
        if (!arEntry.pHandle)
            return false;
        const unsigned int uiState = arEntry.pHandle->uiCtrl & 0x70000000;
        return uiState == 0x10000000 || uiState == 0x20000000;
    }

    unsigned char unk00[0x78];
    unsigned int uiBusyCount;          // 0x78
    unsigned char unk7c[0xc];
    HandleArray_141c98e70 HandlesA;    // 0x88
    unsigned int BusyList;             // 0xc8
};

// src: PC_PDB_2019 0x141c98e70 (ProcessBusyHandles<lambda_0084b712d22f7918840185656ddc6a88>)
unsigned int BSQueuedResourceCollection_141c98e70::BSQueuedResourceCollection_ProcessBusyHandles(const lambda_0084b712d22f7918840185656ddc6a88& aFunctor)
{
    unsigned int* puiIndex = &BusyList;
    unsigned int uiIndex;
    while ((uiIndex = *puiIndex) != 0xffffffff)
    {
        if (IsBusy(HandlesA[uiIndex]) && aFunctor(HandlesA[uiIndex]))
            puiIndex = &HandlesA[uiIndex].uiNext;
        else
        {
            *puiIndex = HandlesA[uiIndex].uiNext;
            --uiBusyCount;
        }
    }
    return uiBusyCount;
}
}   // namespace f4m_141c98e70

// @f4 0x141c99040
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::ProcessBusyHandles<<lambda_29a6501fae908e6cf28bdbdf3984a509> >   bsqueuedresourcecollection.h:192
namespace f4m_141c99050 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry(void*, void*, uint32_t);
}
extern void* DAT_1458d0800;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_2(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_141c99050

// @f4 0x141c99160
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::ProcessBusyHandles<<lambda_abd14c5270b10e4feb50b994dc204c0d> >   bsqueuedresourcecollection.h:192
namespace f4m_141c99170 {
extern "C" void* DAT_1458d0800;
extern "C" void BSResource_EntryDB_Force(void* db, void* handle);

struct ResourceEntry_141c99170 {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode_141c99170 {
    ResourceEntry_141c99170* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList_141c99170 {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode_141c99170* heapData;
        uint8_t localStorage[0x38];
    };
    uint32_t headIndex;

    __forceinline QueuedNode_141c99170* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode_141c99170*>(localStorage) : heapData;
    }

    uint32_t DrainPending_141c99170();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141c99170
uint32_t QueuedResourceList_141c99170::DrainPending_141c99170() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry_141c99170* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_EntryDB_Force(DAT_1458d0800, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace f4m_141c99170

// @f4 0x141c99270
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>   bsqueuedresourcecollection.h:134
namespace f4m_141c99280 {
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSTextureDB {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const DAT_142e2ded8[];
extern const void* const DAT_142e2df90[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor(BSQueuedResourceCollection_BSTextureDB* collection);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>
BSQueuedResourceCollection_BSTextureDB* ConstructBSQueuedResourceCollection_BSTextureDB(BSQueuedResourceCollection_BSTextureDB* collection)
{
    BSQueuedResourceCollectionBase_ctor(collection);
    collection->vtable = DAT_142e2ded8;
    collection->postFlushNotifyVtable = DAT_142e2df90;
    collection->unk88 = 0x80000000;
    BSTArrayBase_ctor(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace f4m_141c99280

// @f4 0x141c992c0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DB   bstarray.inl:43
namespace f4m_141c992d0 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_141c992d0

// @f4 0x141c99360
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry,2>::BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEn   bstsmallarray.inl:129
namespace f4m_141c99370 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_141c99370

// @f4 0x141c99390
// BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSText   bsresourceentry.h:146
namespace f4m_141c993a0 {
void BSResource_EntryBase_ctor_2(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor(void* apArg1)
{
    BSResource_EntryBase_ctor_2(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_141c993a0

// @f4 0x141c993f0
// BSResource::EntryDB<BSTextureDB::DBTraits>::EntryDB<BSTextureDB::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_141c99400 {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor(void* p);
extern "C" uint8_t DAT_142e2dea0[];

struct _141c99400_Derived;
extern "C" _141c99400_Derived* DAT_1458d0800;

struct _141c99400_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _141c99400_Base0() { BSResource_IEntryDB_ctor(this); }
};

struct _141c99400_Base1 {
    uint8_t pad[0x22c80];
    _141c99400_Base1() { BSResource_EntryDBBase_ctor(this); }
};

struct _141c99400_Base2 {
    uint64_t val;
};

struct _141c99400_Derived : public _141c99400_Base0, public _141c99400_Base1, public _141c99400_Base2 {
    // src: reasoned name
    _141c99400_Derived();
};

_141c99400_Derived::_141c99400_Derived() {
    _141c99400_Base2* b = (_141c99400_Base2*)((char*)this + 0x22d80);
    DAT_1458d0800 = b ? (_141c99400_Derived*)((char*)b - 0x22d80) : 0;
    vtbl = DAT_142e2dea0;
}
}   // namespace f4m_141c99400

// @f4 0x141c99460
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<   bsresourceentrydb.h:486
namespace f4m_141c99470 {
extern "C" {
void* BSResource_DAP_Allocate(uint64_t size);
void* memset_f(void* dst, int val, uint64_t size);
void BSResource_Streamer_ctor(void* streamer);
}

namespace BSResource {

struct VolInt_141c99470 {
    volatile uint32_t v;
    explicit VolInt_141c99470(uint32_t x) : v(x) {}
};

struct Queue_141c99470 {
    uint32_t uiLock;
    uint32_t pad04;
    void* pHead;
    void** ppTail;
    Queue_141c99470() : uiLock(0), pHead(0), ppTail(&pHead) {}
};

struct REntryCache_141c99470 {
    VolInt_141c99470 kLock;
    uint32_t pad04;
    void* ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiMinCap;
    uint32_t uiMaxLoad;

    REntryCache_141c99470() : kLock(VolInt_141c99470(0).v) {
        void* tbl = BSResource_DAP_Allocate(0x200);
        ppTable = tbl;
        uiCapacity = 0x40;
        uiTombstones = 0;
        uiCount = 0;
        uiMinCap = 0x10;
        uiMaxLoad = 0;
        memset_f(tbl, 0, 0x200);
    }
};

struct Streamer_141c99470 {
    uint8_t raw[0x22500];
    Streamer_141c99470() { BSResource_Streamer_ctor(this); }
};

struct EntryDBBase_141c99470 {
    void* p0;
    uint32_t ui8;
    uint8_t bC;
    uint8_t pad0d[0x73];
    REntryCache_141c99470 kCache;
    uint8_t padA8[0x58];
    Streamer_141c99470 kStreamer;
    Queue_141c99470 aQueues[64];
    uint32_t uiCur;

    EntryDBBase_141c99470();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x141c99470
EntryDBBase_141c99470::EntryDBBase_141c99470()
    : p0(0), ui8(8), bC(0), uiCur(0)
{
}

} // namespace BSResource
}   // namespace f4m_141c99470

// @f4 0x141c99540
// BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>::NativeDesc<BSGraphics::TextureHeader>   bstexturestreamertypes.h:126
namespace f4m_141c99550 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// One 0x18-byte slot.
struct Slot
{
    uint64_t data[3];
};

void BSTextureStreamer_TextureDescHeader_ctor(void* base, uint32_t mode);
void BSTextureStreamer_ChunkDesc_ctor(Slot* slot);
void BSFixedString_ctor_2(FixedString* string);

// Four slots and a name on top of the base part.
struct SlotOwner
{
    uint64_t unknown00;
    uint16_t unknown08[3];
    uint16_t entrySize;  // 0x0e
    void* current;       // 0x10
    Slot slots[4];       // 0x18
    FixedString name;    // 0x78

    SlotOwner* BSTextureStreamer_NativeDesc_ctor();
};

// Constructor: builds the base part, the four slots and the name, then sets the entry size.
SlotOwner* SlotOwner::BSTextureStreamer_NativeDesc_ctor()
{
    BSTextureStreamer_TextureDescHeader_ctor(this, 0);
    current = 0;
    Slot* slot = slots;
    for (int i = 3; i >= 0; --i)
    {
        BSTextureStreamer_ChunkDesc_ctor(slot);
        ++slot;
    }
    BSFixedString_ctor_2(&name);
    entrySize = 0x18;
    return this;
}
}   // namespace f4m_141c99550

// @f4 0x141c995b0
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextu
namespace f4m_141c995c0 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141c995c0

// @f4 0x141c995d0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTra   bstlocklessqueue.h:386
namespace f4m_141c995e0 {
struct _141c995e0_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _141c995e0_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _141c995e0_Ring {
    void* buf[2048];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _141c995e0_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(_141c995e0_Ring* r, _141c995e0_Entry* e);

struct LockFreeEntryMap_141c995e0 {
    _141c995e0_Entry entries[1024];
    _141c995e0_Ring ring1;
    _141c995e0_Ring ring2;

    LockFreeEntryMap_141c995e0();
};

// Initializes the lock-free entry map and enqueues all 1024 free entries.
// src: reasoned name
LockFreeEntryMap_141c995e0::LockFreeEntryMap_141c995e0() {
    for (int i = 0; i < 1024; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add(&ring2, &entries[i]);
    }
}
}   // namespace f4m_141c995e0

// @f4 0x141c997b0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextu   bstlocklessqueue.h:193
namespace f4m_141c997c0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x4000];
    uint32_t count4000;
    char unknown4004[0x7c];
    uint32_t count4080;
    char unknown4084[0x7c];
    uint32_t count4100;
    char unknown4104[0x7c];
    uint32_t count4180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count4000 = 0;
    count4100 = 0;
    count4080 = 0;
    count4180 = 0;
    return this;
}
}   // namespace f4m_141c997c0

// @f4 0x141c997f0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::REn   bsresourceentrycache.h:341
namespace f4m_141c99800 {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable141c99800 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable141c99800();
};

SlotTable141c99800::SlotTable141c99800()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace f4m_141c99800

// @f4 0x141c999a0
// BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:436
namespace f4m_141c999b0 {
extern "C" void BSFixedString_ctor_3(void* self);

struct Src_141c999b0 {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
};

struct Dst_141c999b0 {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
};

extern "C" Dst_141c999b0* EntryDBTraits_CArgs_ctor(Dst_141c999b0* self, Src_141c999b0* src, Src_141c999b0* src2)
{
    self->unk00 = src2->unk00;
    self->unk04 = src2->unk04;
    self->unk05 = src2->unk05;
    self->unk06 = src2->unk06;
    self->unk07 = src2->unk07;
    self->unk08 = src2->unk08;
    BSFixedString_ctor_3(reinterpret_cast<uint8_t*>(self) + 0x10);
    return self;
}
}   // namespace f4m_141c999b0

// @f4 0x141c999f0
// BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:440
namespace f4m_141c99a00 {
uint64_t BSFixedString_ctor_3(uint64_t, uint64_t);

uint64_t EntryDBTraits_CArgs_ctor_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>((arg2 + 16) - 0xc);
    *reinterpret_cast<uint8_t*>((arg1 + 16) - 0xc) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((arg2 + 16) - 0xb);
    *reinterpret_cast<uint8_t*>((arg1 + 16) - 0xb) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>((arg2 + 16) - 0xa);
    *reinterpret_cast<uint8_t*>((arg1 + 16) - 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value7));
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>((arg2 + 16) - 0x9);
    *reinterpret_cast<uint8_t*>((arg1 + 16) - 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
    const uint8_t value11 = *reinterpret_cast<const uint8_t*>((arg2 + 16) - 0x8);
    *reinterpret_cast<uint8_t*>((arg1 + 16) - 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    BSFixedString_ctor_3((arg1 + 16), (arg2 + 16));
    return arg1;
}
}   // namespace f4m_141c99a00

// @f4 0x141c99a40
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry::HandleEntry   bsqueuedresourcecollection.h:109
namespace f4m_141c99a50 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void BSFixedString_ctor_4(uint8_t* destination, uint8_t* source);

Object* BSQueuedResourceCollection_HandleEntry_ctor(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    BSFixedString_ctor_4(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace f4m_141c99a50

// @f4 0x141c99a90
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry::HandleEntry   bsqueuedresourcecollection.h:104
namespace f4m_141c99aa0 {
void BSFixedString_ctor_4(void* apThis, void* apArg);

void** BSQueuedResourceCollection_HandleEntry_ctor_2(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	BSFixedString_ctor_4(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace f4m_141c99aa0

// @f4 0x141c99b00
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::~BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>
namespace f4m_141c99b10 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void BSTArray_Clear(Member88* member, bool freeBlock) throw();
void BSTArrayBase_dtor(ArrayCount* count) throw();
void IEntryDB_PostFlushNotify_dtor(Member60* member) throw();
void QueuedFile_dtor(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { IEntryDB_PostFlushNotify_dtor(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { BSTArrayBase_dtor(this); }
};

// A block owner whose array count sits at +0x38.  src: reasoned name
struct Member88 {
    char unknown000[0x38];
    ArrayCount count;
    ~Member88() { BSTArray_Clear(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { QueuedFile_dtor(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner141c99b10 : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner141c99b10();
};

// The members and the base are torn down.
Owner141c99b10::~Owner141c99b10()
{
}
}   // namespace f4m_141c99b10

// @f4 0x141c99b50
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::~BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::D   bstarray.inl:155
namespace f4m_141c99b60 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_141c99b60

// @f4 0x141c99ba0
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry,2>::~BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleE
namespace f4m_141c99bb0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_141c99bb0

// @f4 0x141c99bd0
// BSResource::EntryDB<BSTextureDB::DBTraits>::~EntryDB<BSTextureDB::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_141c99be0 {
extern void* DAT_142e2dea0[];extern void* DAT_1458d0800;
struct Manager;struct Entry{void* field00;void* field08;void* field10;void BSFixedString_dtor();};struct Queue{void BSResource_EntryBucketQueue_Process(Manager**);};struct Member{void BSResource_REntryCache_Clear();};struct Manager{void BSResource_EntryDBBase_EmptyLoadQueue();};void BSResource_DAP_Deallocate(void*);
// The shared headers do not yet describe this manager's large embedded layout.
struct Object{void* vtable;void BSResource_IEntryDB_dtor();void BSResource_EntryDB_dtor();};
void Object::BSResource_EntryDB_dtor(){vtable=DAT_142e2dea0;Manager* manager=reinterpret_cast<Manager*>(reinterpret_cast<char*>(this)+0x100);manager->BSResource_EntryDBBase_EmptyLoadQueue();{Manager* current=manager;for(size_t count=64;count;--count)reinterpret_cast<Queue*>(reinterpret_cast<char*>(manager)+0x22600)->BSResource_EntryBucketQueue_Process(&current);}DAT_1458d0800=0;Entry* end=reinterpret_cast<Entry*>(reinterpret_cast<char*>(manager)+0x22510);for(int i=1023;i>=0;--i)(--end)->BSFixedString_dtor();reinterpret_cast<Member*>(reinterpret_cast<char*>(manager)+0x80)->BSResource_REntryCache_Clear();BSResource_DAP_Deallocate(*reinterpret_cast<void**>(reinterpret_cast<char*>(manager)+0x88));BSResource_IEntryDB_dtor();}
}   // namespace f4m_141c99be0

// @f4 0x141c99c90
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB   bsresourceentrydb.h:488
namespace f4m_141c99ca0 {
struct BSFixedString
{
    ~BSFixedString();
    uint8_t unknown000[0x18];
};

extern "C" void BSResource_REntryCache_Clear(void* object);
extern "C" void BSResource_DAP_Deallocate(void* object);

struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080[8];
    void* unknown088;
    uint8_t unknown090[0x1c480];
    BSFixedString strings[0x400];
};

void BSResource_EntryDBBase_dtor(Object* object)
{
    int count = 0x3ff;
    BSFixedString* element = &object->strings[0x400];
    do
    {
        --element;
        element->~BSFixedString();
    } while (--count >= 0);
    BSResource_REntryCache_Clear(&object->unknown080);
    BSResource_DAP_Deallocate(object->unknown088);
}
}   // namespace f4m_141c99ca0

// @f4 0x141c99d70
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::~RE   bsresourceentrycache.h:346
namespace f4m_141c99d80 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor(NiAVObject* object)
{
    BSResource_REntryCache_Clear(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_141c99d80

// @f4 0x141c99d90
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:449
namespace f4m_141c99da0 {
void BSFixedString_dtor(void* string);

struct Entry_141c99da0 {
    char name[0x18];
};

struct Table_141c99da0 {
    char unk00[0x1c410];
    Entry_141c99da0 entries[0x400];  // 1c410
};

// src: reasoned; releases the name of every entry, last first (an array destructor). Name unknown.
void BSResource_Streamer_dtor(Table_141c99da0* table)
{
    int i = 0x3ff;
    Entry_141c99da0* entry = table->entries + 0x400;
    for (; i >= 0; --i) {
        --entry;
        BSFixedString_dtor(entry);
    }
}
}   // namespace f4m_141c99da0

// @f4 0x141c99eb0
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::`scalar deleting destructor'
namespace f4m_141c99ec0 {
// src: PC_PDB_2019 0x141c99ec0
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x141c99ec0
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* BSQueuedResourceCollection_scalar_deleting_destructor(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_141c99ec0

// @f4 0x141c99f40
// BSResource::EntryDB<BSTextureDB::DBTraits>::`scalar deleting destructor'
namespace f4m_141c99f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryDB_dtor(void*, int);

void* BSResource_EntryDB_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSResource_EntryDB_dtor(apArg1, apArg2);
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
}   // namespace f4m_141c99f50

// @f4 0x141c99fa0
// ITextureDB::`scalar deleting destructor'
namespace f4m_141c99fb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ITextureDB, vtable slot 0 is its scalar deleting destructor)
class ITextureDB
{
public:
	virtual ~ITextureDB() {}

	void* ITextureDB_scalar_deleting_destructor(unsigned int flags);
};

void* ITextureDB::ITextureDB_scalar_deleting_destructor(unsigned int flags)
{
	this->ITextureDB::~ITextureDB();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141c99fb0

// @f4 0x141c99ff0
// BSTextureDB::`anonymous namespace'::NiTextureDBForwarded::`scalar deleting destructor'
namespace f4m_141c9a000 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ITextureDB, vtable slot 0 is its scalar deleting destructor)
class ITextureDB
{
public:
	virtual ~ITextureDB() {}

	void* BSTextureDB_NiTextureDBForwarded_scalar_deleting_destructor(unsigned int flags);
};

void* ITextureDB::BSTextureDB_NiTextureDBForwarded_scalar_deleting_destructor(unsigned int flags)
{
	this->ITextureDB::~ITextureDB();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141c9a000

// @f4 0x141c9a040
// BSTextureDB::QueuedHandles::`scalar deleting destructor'
namespace f4m_141c9a050 {
// Vtables (from .rdata)
extern "C" const unsigned char DAT_142e2dfb8[];
extern "C" const unsigned char DAT_142e2e070[];

// MemoryManager globals (from .data)
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// Callees
extern "C" void BSTArray_Clear(void* a1, bool a2);
extern "C" void BSTArrayBase_dtor(void* a1);
extern "C" void IEntryDB_PostFlushNotify_dtor(void* a1);
extern "C" void QueuedFile_dtor(void* a1);
extern "C" void MemoryManager_UpdateInitState(void* a1, void* a2);
extern "C" void MemoryManager_Deallocate(void* a1, void* a2, bool a3);

// BSTextureDB::QueuedHandles layout (from PDB 1.10.155)
// vtable at +0x00, second vtable at +0x60, queue at +0x88, BSTArrayBase at +0xC0
struct QueuedHandles
{
    void* vftable;           // +0x00
    char pad08[0x58];        // +0x08
    void* secondVftable;     // +0x60
    char pad68[0x20];        // +0x68
    char queue[0x38];        // +0x88
    BSTArrayBase handles;    // +0xC0
};

// BSTextureDB::QueuedHandles::`scalar deleting destructor'  // src: PDB 1.10.155
QueuedHandles* BSTextureDB_QueuedHandles_scalar_deleting_destructor(QueuedHandles* pQueuedHandles, int flags)
{
    void* pVftable = (void*)DAT_142e2dfb8;
    void* pSecondVftable = (void*)DAT_142e2e070;
    pQueuedHandles->vftable = pVftable;
    char* pQueue = (char*)pQueuedHandles + 0x88;
    *(void**)(pQueue - 0x28) = pSecondVftable;
    BSTArray_Clear(pQueue, true);
    BSTArrayBase_dtor(pQueue + 0x38);
    IEntryDB_PostFlushNotify_dtor(pQueue - 0x28);
    QueuedFile_dtor(pQueuedHandles);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, pQueuedHandles, false);
    }
    return pQueuedHandles;
}
}   // namespace f4m_141c9a050

// @f4 0x141c9a430
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:534
namespace f4m_141c9a440 {
struct _141c9a440_VolInt {
    volatile long v;
    _141c9a440_VolInt() {}
    explicit _141c9a440_VolInt(long x) : v(x) {}
};

static __forceinline long _141c9a440_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c9a440_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfAvailImpl(_141c9a440_Lock* self, void* arg);
}


struct _141c9a440_Lock {
    _141c9a440_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c9a440_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c9a440_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c9a440(void* arg);
};


void _141c9a440_Lock::WithReadLock_141c9a440(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c9a440

// @f4 0x141c9a4e0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:254
namespace f4m_141c9a4f0 {
struct _141c9a4f0_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _141c9a4f0_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436f10c8[];
_141c9a4f0_Key** BSResource_REntryCache_Search(void* self, const _141c9a4f0_Key* key, void* sentinel);
uint32_t BSResource_Entry_ReplicateIfAvailable(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_141c9a4f0(void* self, const _141c9a4f0_Key* key) {
    _141c9a4f0_Key** p = BSResource_REntryCache_Search(self, key, DAT_1436f10c8);
    if (p && *p && *p != (_141c9a4f0_Key*)DAT_1436f10c8) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailable(*p);
        }
    }
    return 0;
}
}   // namespace f4m_141c9a4f0

// @f4 0x141c9a560
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:548
namespace f4m_141c9a570 {
struct _141c9a570_VolInt {
    volatile long v;
    _141c9a570_VolInt() {}
    explicit _141c9a570_VolInt(long x) : v(x) {}
};

static __forceinline long _141c9a570_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c9a570_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl(_141c9a570_Lock* self, void* arg);
}


struct _141c9a570_Lock {
    _141c9a570_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c9a570_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c9a570_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c9a570(void* arg);
};


void _141c9a570_Lock::WithReadLock_141c9a570(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailOrBusyImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c9a570

// @f4 0x141c9a610
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:275
namespace f4m_141c9a620 {
struct _141c9a620_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _141c9a620_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436f10c8[];
_141c9a620_Key** BSResource_REntryCache_Search(void* self, const _141c9a620_Key* key, void* sentinel);
uint32_t BSResource_Entry_ReplicateIfAvailableOrBusy(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_141c9a620(void* self, const _141c9a620_Key* key) {
    _141c9a620_Key** p = BSResource_REntryCache_Search(self, key, DAT_1436f10c8);
    if (p && *p && *p != (_141c9a620_Key*)DAT_1436f10c8) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailableOrBusy(*p);
        }
    }
    return 0;
}
}   // namespace f4m_141c9a620

// @f4 0x141c9a690
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:167
namespace f4m_141c9a6a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_141c9a6a0

// @f4 0x141c9a810
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::Add   bstarray.inl:602
namespace f4m_141c9a820 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c5bf48[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown141c9a820Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown141c9a820Functor {
    const void* const* vtable;
    Unknown141c9a820Allocator* allocator;
};

struct Unknown141c9a820Field {
    void* unk00;
};

void BSFixedString_ctor_4(Unknown141c9a820Field* field, Unknown141c9a820Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown141c9a820Item {
    Unknown141c9a820Item(Unknown141c9a820Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        BSFixedString_ctor_4(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown141c9a820Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown141c9a820 {
public:
    Unknown141c9a820Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown141c9a820Item*>(items);
    }

    uint32_t BSTArray_Add(Unknown141c9a820Item& item);

    Unknown141c9a820Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown141c9a820::BSTArray_Add(Unknown141c9a820Item& item)
{
    Unknown141c9a820Functor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = DAT_142c496c8;
    new (Data() + index) Unknown141c9a820Item(static_cast<Unknown141c9a820Item&&>(item));
    return index;
}
}   // namespace f4m_141c9a820

// @f4 0x141c9a8c0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::AddUninitialized   bstarray.inl:731
namespace f4m_141c9a8d0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_141c9a8d0

// @f4 0x141c9a910
// BSResource::EntryDB<BSTextureDB::DBTraits>::CachedGetAt   bsresourceentrydb.h:1664
namespace f4m_141c9a920 {
class NiObject;

struct ObjectPointer
{
    NiObject* object;

    ObjectPointer& BSResource_RHandleType_op_assign(NiObject* other);
};

struct ObjectLookup
{
    NiObject* BSResource_REntryCache_AcquireIfAvailOrBusy(const void* key);
    NiObject* BSResource_REntryCache_AcquireIfAvail(const void* key);
};

struct ObjectOwner
{
    bool BSResource_EntryDB_CachedGetAt(const void* key, ObjectPointer& result, bool alternate);
};

// Looks the key up in the lookup table at +0x180 (one of two searches) and stores the
// object found, if any, into the result pointer; returns whether one was found.
bool ObjectOwner::BSResource_EntryDB_CachedGetAt(const void* key, ObjectPointer& result, bool alternate)
{
    ObjectLookup* lookup = reinterpret_cast<ObjectLookup*>(reinterpret_cast<uint8_t*>(this) + 0x180);
    NiObject* object = alternate ? lookup->BSResource_REntryCache_AcquireIfAvailOrBusy(key) : lookup->BSResource_REntryCache_AcquireIfAvail(key);
    bool found = object != 0;
    if (result.object == object)
        result.BSResource_RHandleType_op_assign(0);
    result.BSResource_RHandleType_op_assign(object);
    return found;
}
}   // namespace f4m_141c9a920

// @f4 0x141c9a980
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::CachedGetAt   bsresourceentrydb.h:830
namespace f4m_141c9a990 {
void* BSResource_REntryCache_AcquireIfAvailOrBusy(void* table, void* key); // finds or creates
void* BSResource_REntryCache_AcquireIfAvail(void* table, void* key); // finds

// src: reasoned
struct Owner_141c9a990
{
    bool BSResource_EntryDBBase_CachedGetAt(void* key, void** result, bool create);

    uint8_t unk00[0x80];
    uint8_t table[0x20]; // 0x80
};

// Looks the key up in the owner's table (creating the entry when asked); returns whether one was found.
bool Owner_141c9a990::BSResource_EntryDBBase_CachedGetAt(void* key, void** result, bool create)
{
    void* entry;
    if (create)
        entry = BSResource_REntryCache_AcquireIfAvailOrBusy(table, key);
    else
        entry = BSResource_REntryCache_AcquireIfAvail(table, key);
    *result = entry;
    return entry != NULL;
}
}   // namespace f4m_141c9a990

// @f4 0x141c9a9d0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::CallWaitForEntry   bsresourceentrydb.h:637
namespace f4m_141c9a9e0 {
char BSResource_EntryDBBaseUtil_WaitForEntry(uint64_t, uint8_t, uint32_t, uint64_t);
char BSTextureDB_DBTraits_UserWaitForEntry(uint64_t, uint32_t);

uint8_t BSResource_EntryDBBase_CallWaitForEntry(uint64_t value, uint64_t count, uint8_t index, uint32_t flags, uint64_t total)
{
    char offset;

    offset = BSTextureDB_DBTraits_UserWaitForEntry(count, flags);
    if (offset == '\0')
    {
        offset = BSResource_EntryDBBaseUtil_WaitForEntry(count, index, flags, total);
        if (offset == '\0')
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141c9a9e0

// @f4 0x141c9aa40
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_141c9aa50 {
struct EntryNode_141c9aa50 {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode_141c9aa50* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_141c9aa50* apEntry);

struct QueueSlot_141c9aa50 {
    EntryNode_141c9aa50* pHead;
    EntryNode_141c9aa50** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_141c9aa50* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_141c9aa50 {
    QueueSlot_141c9aa50 Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_141c9aa50* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_141c9aa50 {
    uint64_t aHeader[17600];
    BucketQueue_141c9aa50 CancelQueue;

    void CancelEntry(EntryNode_141c9aa50* apEntry);
};

// src: PC_PDB_2019 0x141c9aa50
void EntryDBBase_141c9aa50::CancelEntry(EntryNode_141c9aa50* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_141c9aa50

// @f4 0x141c9aa90
// BSResource::EntryDB<BSTextureDB::DBTraits>::CancelLoads   bsresourceentrydb.h:1688
namespace f4m_141c9aaa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue(void*);

void BSResource_EntryDB_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue(&apArg1->m100);
}
}   // namespace f4m_141c9aaa0

// @f4 0x141c9aaa0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextu   bstlocklessqueue.h:202
namespace f4m_141c9aab0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141c9aab0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141c9aab0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x800];  // 0
    Bucket_141c9aab0 buckets[4];    // 4000
};

void Object_141c9aab0::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141c9aab0

// @f4 0x141c9aae0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Cle   bsresourceentrycache.h:756
namespace f4m_141c9aaf0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_141c9aaf0

// @f4 0x141c9abb0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Cre   bsresourceentrycache.h:783
namespace f4m_141c9abc0 {
struct Result1;

struct Result1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryBase_ctor_2(Result1*, unsigned __int64, unsigned int);

Result1* BSResource_REntryCache_Create_2(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x30, 0, false));
	if (r1)
	{
	BSResource_EntryBase_ctor_2(r1, auiArg1, (unsigned int)auiArg2);
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141c9abc0

// @f4 0x141c9ac40
// BSResource::EntryDB<BSTextureDB::DBTraits>::Demand   bsresourceentrydb.h:1604
namespace f4m_141c9ac50 {
void BSResource_EntryDBBase_Demand(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDB_Demand(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	BSResource_EntryDBBase_Demand(auiArg0 + 0x100, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_141c9ac50

// @f4 0x141c9ac70
// BSResource::EntryDB<BSTextureDB::DBTraits>::Demand   bsresourceentrydb.h:1624
namespace f4m_141c9ac80 {
struct ResourceId
{
    uint32_t name;
    uint32_t extension;
    uint32_t directory;
};

struct ResourceHandle;
struct ResourceLoadContext;
struct ResourceDatabase
{
    void* entries;
};
struct ResourceCache
{
    uint8_t cacheState[0x100];
    ResourceDatabase database;

    uint32_t BSResource_EntryDB_Demand_2(const char* path, ResourceHandle* handle, bool create, ResourceLoadContext* context);
};

ResourceId* BSResource_ID_ctor(ResourceId* id, const char* path);
uint32_t BSResource_EntryDBBase_Demand(ResourceDatabase* database, const char* path, const ResourceId* id,
                       ResourceHandle* handle, bool create, ResourceLoadContext* context);

uint32_t ResourceCache::BSResource_EntryDB_Demand_2(const char* path, ResourceHandle* handle, bool create, ResourceLoadContext* context)
{
    ResourceId id;
    return BSResource_EntryDBBase_Demand(&database, path, BSResource_ID_ctor(&id, path), handle, create, context);
}
}   // namespace f4m_141c9ac80

// @f4 0x141c9ace0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::Demand   bsresourceentrydb.h:914
namespace f4m_141c9acf0 {
struct FUN_141c9acf0_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
void* BSResource_REntryCache_Acquire_2(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_op_assign(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry(FUN_141c9acf0_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand(FUN_141c9acf0_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = BSResource_REntryCache_Acquire(&owner->table, key, (void*)&BSResource_REntryCache_NoOpFunctor);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, key))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_2(&owner->table, key, &args);
        }
        SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_DemandEntry(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_141c9acf0

// @f4 0x141c9adf0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::Demand   bsresourceentrydb.h:1078
namespace f4m_141c9ae00 {
void BSResource_EntryDBBase_Demand(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDBBase_Demand_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	BSResource_EntryDBBase_Demand(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_141c9ae00

// @f4 0x141c9ae20
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::Demand   bsresourceentrydb.h:1099
namespace f4m_141c9ae30 {
struct TempBuffer {
    uint8_t data[0x10];
};

void* BSResource_ID_ctor(TempBuffer* buffer);
void BSResource_EntryDBBase_Demand(void* target, void* a, void* b, void* c, bool flag, void* extra);

void BSResource_EntryDBBase_Demand_3(void* target, void* arg2, void* arg3, bool arg4, void* arg5)
{
    TempBuffer buffer;
    BSResource_EntryDBBase_Demand(target, arg2, BSResource_ID_ctor(&buffer), arg3, arg4, arg5);
}
}   // namespace f4m_141c9ae30

// @f4 0x141c9ae80
// BSTextureDB::`anonymous namespace'::NiTextureDBForwarded::Demand   bstexturedb.cpp:42
namespace f4m_141c9ae90 {
extern void BSTextureDB_Demand(void*, void*, char, char, int, char, char, char);

void BSTextureDB_NiTextureDBForwarded_Demand(void* p1, void* p2, void* p3, char p4, char p5, int p6, char p7, char p8, char p9)
{
    BSTextureDB_Demand(p2, p3, p4, p5, p6, p7, p8, p9);
}
}   // namespace f4m_141c9ae90

// @f4 0x141c9aee0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::DemandEntry   bsresourceentrydb.h:723
namespace f4m_141c9aef0 {
// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int BSResource_RHandleType_op_assign(void* owner, Context* second);
void BSFixedString_ctor_2(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void BSTextureDB_DBTraits_Create(RefCountedObject** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, name, second, &found, &state, flag);
    BSResource_RHandleType_op_assign(owner, second);
    if (state == 1) {
        BSFixedString text;
        BSFixedString_ctor_2(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = BSFixedString_QString(&text);
            }
        }
        BSTextureDB_DBTraits_Create(&found, name, extra, &second->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(second);
        BSFixedString_dtor(&text);
    }
    RefCountedObject* owned = found;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace f4m_141c9aef0

// @f4 0x141c9b000
// BSResource::EntryDB<BSTextureDB::DBTraits>::DoLoadIfSameOrBetter   bsresourceentrydb.h:1371
namespace f4m_141c9b010 {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter(char*, int, unsigned char);
void BSResource_EntryDB_DoLoadIfSameOrBetter(char* self, int a) { BSResource_EntryDBBase_PopIfSameOrBetter(self + 0x100, a, 1); }
}   // namespace f4m_141c9b010

// @f4 0x141c9b010
// BSResource::EntryDB<BSTextureDB::DBTraits>::DoMergeLoadsFromTo   bsresourceentrydb.h:1369
namespace f4m_141c9b020 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule(&apArg1->m200);
}
}   // namespace f4m_141c9b020

// @f4 0x141c9b020
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::DoOnRequeue   bsqueuedresourcecollection.h:213
namespace f4m_141c9b030 {
void BSQueuedResourceCollection_ProcessBusyHandles_2(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	BSQueuedResourceCollection_ProcessBusyHandles_2(apThis, &iValue);
}
}   // namespace f4m_141c9b030

// @f4 0x141c9b0f0
// BSResource::EntryDB<BSTextureDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_141c9b100 {
void BSResource_EntryBucketQueue_Process(void* arg, void* local);

void BSResource_EntryDB_FlushReleases_2(void* base)
{
    char* p = (char*)base;
    p += 0x100;
    void* local = p;
    p += 0x22600;
    BSResource_EntryBucketQueue_Process(p, &local);
}
}   // namespace f4m_141c9b100

// @f4 0x141c9b120
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::ForceLoadEntry   bsresourceentrydb.h:768
namespace f4m_141c9b130 {
struct Resource;
struct ResourceRequest;
struct ResourceRegistry;

struct FixedString
{
    const char* entry;
};

struct LookupResult
{
    void* entry;
    bool pending;
    FixedString name;
};

struct DeferredQueue
{
    uint32_t lock;
    Resource* head;
    Resource** tail;
};

struct ReleaseRing
{
    DeferredQueue queues[64];
    volatile uint32_t currentQueue;
};

struct ResourcePool
{
    ResourceRegistry* Registry()
    {
        return reinterpret_cast<ResourceRegistry*>(reinterpret_cast<char*>(this) + 0x100);
    }

    ReleaseRing& DeferredReleases()
    {
        return *reinterpret_cast<ReleaseRing*>(reinterpret_cast<char*>(this) + 0x22600);
    }

    void BSResource_EntryDBBase_ForceLoadEntry(Resource* resource, ResourceRequest* request);
};

void BSFixedString_ctor_2(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void* BSResource_Streamer_PopMatchingEntry(ResourceRegistry* registry, Resource* resource, LookupResult* result);
void BSResource_EntryDBBase_LoadEntryFromQueue(ResourcePool* pool, Resource* resource, LookupResult* result, bool immediate);
uint32_t BSResource_EntryDBBaseUtil_ForceWaitAction(Resource* resource, ResourceRequest* request);
void BSResource_EntryQueue_Push(DeferredQueue* queue, Resource* resource);

// BSResource::EntryDBBase<...>::ForceLoadEntry  // src: PDB 1.10.155
void ResourcePool::BSResource_EntryDBBase_ForceLoadEntry(Resource* resource, ResourceRequest* request)
{
    LookupResult result;
    result.entry = 0;
    result.pending = true;
    BSFixedString_ctor_2(&result.name);

    if (BSResource_Streamer_PopMatchingEntry(Registry(), resource, &result))
    {
        BSResource_EntryDBBase_LoadEntryFromQueue(this, resource, &result, false);
    }
    else if (BSResource_EntryDBBaseUtil_ForceWaitAction(resource, request) == 1)
    {
        ReleaseRing& ring = DeferredReleases();
        unsigned int bucket = ring.currentQueue + 63;
        bucket &= 0x3F;
        BSResource_EntryQueue_Push(&ring.queues[bucket], resource);
    }

    BSFixedString_dtor(&result.name);
}
}   // namespace f4m_141c9b130

// @f4 0x141c9b1d0
// BSTextureDB::`anonymous namespace'::NiTextureDBForwarded::GetTexture   bstexturedb.cpp:37
namespace f4m_141c9b1e0 {
void BSTextureDB_GetTexture_2(void*, void*, void*);

void BSTextureDB_NiTextureDBForwarded_GetTexture(void* apArg1, void* apArg2, void* apArg3)
{
    BSTextureDB_GetTexture_2(apArg2, apArg3, apArg3);
}
}   // namespace f4m_141c9b1e0

// @f4 0x141c9b1e0
// BSTextureDB::GetTextureRefCount   bstexturedb.cpp:131
namespace f4m_141c9b1f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
};
int BSTextureDB_GetTextureRefCount(const UnknownRecord* record)
{
    return record->unk34;
}
}   // namespace f4m_141c9b1f0

// @f4 0x141c9b1f0
// BSTSingletonSDM<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141c9b200 {
extern unsigned char DAT_145edb760[];
extern void* DAT_1458d0800;
void* BSResource_EntryDB_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1458d0800 == 0)
    {
        DAT_1458d0800 = BSResource_EntryDB_ctor(DAT_145edb760);
    }
}
}   // namespace f4m_141c9b200

// @f4 0x141c9b220
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSTextureDB::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_141c9b230 {
extern unsigned char DAT_145edb760[];
extern void* DAT_1458d0800;
void* BSResource_EntryDB_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1458d0800 == 0)
    {
        DAT_1458d0800 = BSResource_EntryDB_ctor(DAT_145edb760);
    }
}
}   // namespace f4m_141c9b230

// @f4 0x141c9b260
// BSTSingletonSDM<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141c9b270 {
// BSResource::EntryDB<BSTextureDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSTextureDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSTextureDB_DBTraits();
};

extern BSResource_EntryDBBSTextureDB_DBTraits* g_1458d0800;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSTextureDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSTextureDB_DBTraitsSDM::KillSDM()
{
    if (g_1458d0800) {
        g_1458d0800->~BSResource_EntryDBBSTextureDB_DBTraits();
        g_1458d0800 = nullptr;
    }
}
}   // namespace f4m_141c9b270

// @f4 0x141c9b290
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSTextureDB::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_141c9b2a0 {
// BSResource::EntryDB<BSTextureDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSTextureDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSTextureDB_DBTraits();
};

extern BSResource_EntryDBBSTextureDB_DBTraits* g_1458d0800;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSTextureDB::DBTraits>>>>
struct BSResource_EntryDBBSTextureDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSTextureDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1458d0800) {
        g_1458d0800->~BSResource_EntryDBBSTextureDB_DBTraits();
        g_1458d0800 = nullptr;
    }
}
}   // namespace f4m_141c9b2a0

// @f4 0x141c9b2d0
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::OnErrorImpl   bsqueuedresourcecollection.h:244
namespace f4m_141c9b2e0 {
// Does nothing (an empty override or callback).
void BSQueuedResourceCollection_OnErrorImpl()
{
}
}   // namespace f4m_141c9b2e0

// @f4 0x141c9b2e0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::OnWaitForEntry   bsresourceentrydb.h:845
namespace f4m_141c9b2f0 {
extern "C" bool BSTextureDB_DBTraits_UserWaitForEntry(void* self, uint32_t a);
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* self, uint8_t a, uint32_t b, void* c);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry(void* self, void* b, void* c);

extern "C" void BSResource_EntryDBBase_OnWaitForEntry(void* self, void* rdx, uint8_t r8b, uint32_t r9d, void* stackArg)
{
    bool al = BSTextureDB_DBTraits_UserWaitForEntry(rdx, r9d);
    if (!al) {
        al = BSResource_EntryDBBaseUtil_WaitForEntry(rdx, r8b, r9d, stackArg);
        if (!al) {
            BSResource_EntryDBBase_ForceLoadEntry(self, rdx, stackArg);
        }
    }
}
}   // namespace f4m_141c9b2f0

// @f4 0x141c9b350
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::PollState   bsresourceentrydb.h:1104
namespace f4m_141c9b360 {
extern "C" uint32_t BSResource_REntryCache_PollState(void* self);
extern "C" void* BSResource_SDirectory2_GetReader(void** outHandle);
extern "C" bool BSResource_SDirectory2_Exists(void* self, void* ptr);
extern "C" void SDirectory2_HandlePolicy_ReleaseReader(void* handle);

extern "C" uint32_t BSResource_EntryDBBase_PollState(void* self, void* ptr)
{
    uint32_t result = BSResource_REntryCache_PollState(reinterpret_cast<uint8_t*>(self) + 0x80);
    if (result == 0x60000000U) {
        void* handle;
        void* objPtr = BSResource_SDirectory2_GetReader(&handle);
        bool ok = BSResource_SDirectory2_Exists(*reinterpret_cast<void**>(objPtr), ptr);
        SDirectory2_HandlePolicy_ReleaseReader(handle);
        if (ok) {
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_141c9b360

// @f4 0x141c9b3b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Pol   bsresourceentrycache.h:747
namespace f4m_141c9b3c0 {
struct _141c9b3c0_VolInt {
    volatile long v;
    _141c9b3c0_VolInt() {}
    explicit _141c9b3c0_VolInt(long x) : v(x) {}
};

static __forceinline long _141c9b3c0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c9b3c0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_PollStateImpl(_141c9b3c0_Lock* self, void* arg);
}


struct _141c9b3c0_Lock {
    _141c9b3c0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c9b3c0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c9b3c0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c9b3c0(void* arg);
};


void _141c9b3c0_Lock::WithReadLock_141c9b3c0(void* arg) {
    LockRead();
    BSResource_REntryCache_PollStateImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c9b3c0

// @f4 0x141c9b460
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Pol   bsresourceentrycache.h:313
namespace f4m_141c9b470 {
class NiTexture;

template <class T>
class NiPointer
{
public:
    T* ptr;
};

namespace BSTextureDB
{
    struct DBTraits
    {
    };
}

namespace BSResource
{
    enum ResourceState
    {
        kStateMissing = 0x60000000
    };

    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;

        uint64_t AsUInt64() const
        {
            return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
        }
    };

    struct ID : FileID
    {
        uint32_t uiDir;
    };

    struct DAP
    {
    };

    template <class Traits>
    class EntryDB
    {
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class Data, class Args>
    class Entry
    {
    public:
        ID id;
        uint32_t state;
    };

    template <class Data, class Args, class Allocator, unsigned int Size>
    struct EntryCacheTraits
    {
        typedef Entry<Data, Args> EntryType;
    };

    template <class Traits>
    class REntryCache
    {
    public:
        typedef typename Traits::EntryType EntryType;

    private:
        ResourceState PollStateImpl(const ID& arID) const;
    };
}

typedef BSResource::EntryCacheTraits<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<
        BSTextureDB::DBTraits,
        BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> TextureCacheTraits;

typedef BSResource::Entry<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<
        BSTextureDB::DBTraits,
        BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureCacheEntry;

extern TextureCacheEntry DAT_1436f10c8;

TextureCacheEntry** BSResource_REntryCache_Search(const void* cache, const BSResource::ID& arID, const TextureCacheEntry* tombstone);
BSResource::ResourceState BSResource_REntryCache_PollStateImpl(const void* cache, const BSResource::ID& arID);

// src: PC_PDB_2019 0x141c9b470
BSResource::ResourceState BSResource::REntryCache<TextureCacheTraits>::PollStateImpl(const BSResource::ID& arID) const
{
    return BSResource_REntryCache_PollStateImpl(this, arID);
}

BSResource::ResourceState BSResource_REntryCache_PollStateImpl(const void* cache, const BSResource::ID& arID)
{
    const TextureCacheEntry* tombstone = &DAT_1436f10c8;
    TextureCacheEntry** slot = BSResource_REntryCache_Search(cache, arID, tombstone);
    if (slot)
    {
        TextureCacheEntry* entry = *slot;
        if (entry && entry != tombstone)
        {
            uint32_t arDir = arID.uiDir;
            bool fileMatch = (static_cast<uint64_t>(entry->id.uiExt) << 32 | entry->id.uiFile) ==
                             (static_cast<uint64_t>(arID.uiExt) << 32 | arID.uiFile);
            bool dirMatch = entry->id.uiDir == arDir;
            if (fileMatch & dirMatch)
            {
                return static_cast<BSResource::ResourceState>(entry->state & 0x70000000);
            }
        }
    }
    return BSResource::kStateMissing;
}
}   // namespace f4m_141c9b470

// @f4 0x141c9b7b0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:626
namespace f4m_141c9b7c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

struct PoolNode
{
    uint64_t key;
    void* unk08;
    PoolNode* right;
    PoolNode* left;
    void* unk20;
    uintptr_t parentAndColor;
    void** owner;
    void* value;
};

struct PoolEntry
{
    uint32_t id;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    uint8_t b8;
    uint8_t pad9[7];
    void* name;
};

struct Pool
{
    uint8_t pad0000[0x4000];
    PoolNode nodes[0x610];
    PoolEntry entries[0x400];
    long lock;
    uint8_t pad22404[0x8c];
    PoolNode* cursor;
    void* ownerReset[1];
    int32_t count;
};

bool BSResource_Streamer_ConsumeToSchedule(Pool* pool, PoolNode** freeList);
void BSResource_Streamer_ReleaseRequestList(Pool* pool, PoolNode** freeList);
PoolNode* BSResource_Streamer_PruneHeadProcessed(Pool* pool, PoolNode** freeList);
void BSTIntrusiveRBTree_Remove(PoolNode* node);
void BSFixedString_op_assign(void** dst, void** src);

void* BSResource_Streamer_PopRequestIfSameOrBetter(Pool* pool, uint32_t limit, PoolEntry* out)
{
    void* result = 0;
    PoolNode* freeList = 0;
    BSResource_Streamer_ConsumeToSchedule(pool, &freeList);
    do {
        long* lock = &pool->lock;
        uint32_t spins = 0;
        if (_InterlockedCompareExchange(lock, 1, 0) != 0) {
            do {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange(lock, 1, 0) != 0);
        }
        _mm_mfence();
        PoolNode* node = BSResource_Streamer_PruneHeadProcessed(pool, &freeList);
        if (node && (uint32_t)(node->key >> 32) <= limit) {
            result = node->value;
            uint32_t index = (uint32_t)(node - pool->nodes);
            PoolEntry* entry = &pool->entries[index];
            out->id = entry->id;
            out->b4 = entry->b4;
            out->b5 = entry->b5;
            out->b6 = entry->b6;
            out->b7 = entry->b7;
            out->b8 = entry->b8;
            BSFixedString_op_assign(&out->name, &entry->name);
            node->value = 0;
            if (node == pool->cursor) {
                PoolNode* child = node;
                PoolNode* prev = 0;
                PoolNode* n = node->left;
                if (n) {
                    prev = n;
                    for (PoolNode* r = n->right; r; r = r->right)
                        prev = r;
                } else {
                    for (PoolNode* p = (PoolNode*)(node->parentAndColor & ~(uintptr_t)1); p && !prev; ) {
                        if (p->right == child) {
                            prev = p;
                        } else {
                            child = p;
                            p = (PoolNode*)(p->parentAndColor & ~(uintptr_t)1);
                        }
                    }
                }
                pool->cursor = prev;
            }
            BSTIntrusiveRBTree_Remove(node);
            *node->owner = pool->ownerReset[0];
            PoolNode* old = freeList;
            node->owner = 0;
            --pool->count;
            freeList = node;
            node->left = old;
        }
        if (lock) {
            _mm_mfence();
            _InterlockedExchange(lock, 0);
        }
    } while (!result && BSResource_Streamer_ConsumeToSchedule(pool, &freeList));
    BSResource_Streamer_ReleaseRequestList(pool, &freeList);
    return result;
}
}   // namespace f4m_141c9b7c0

// @f4 0x141c9b9d0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:273
namespace f4m_141c9b9e0 {
struct TrackedTreeObj_141c9b9e0 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_141c9b9e0 {
    uint64_t fields0[2];
    TaggedRBNode_141c9b9e0* left;
    TaggedRBNode_141c9b9e0* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_141c9b9e0* obj;

    TaggedRBNode_141c9b9e0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141c9b9e0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_141c9b9e0 {
    uint8_t headerData[0x22490];
    TaggedRBNode_141c9b9e0* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove(TaggedRBNode_141c9b9e0* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_141c9b9e0* PruneExpiredTreeNodes_141c9b9e0(RBTreeOwner_141c9b9e0* owner, TaggedRBNode_141c9b9e0** freeList) {
    TaggedRBNode_141c9b9e0* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_141c9b9e0* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_141c9b9e0* child = cur;
        TaggedRBNode_141c9b9e0* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_141c9b9e0* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_141c9b9e0

// @f4 0x141c9bbf0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_141c9bc00 {
namespace BSResource {

struct Entry_141c9bc00 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_141c9bc00 {
    const char* pData;
};

struct CArgs_141c9bc00 {
    uint32_t f0;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    uint8_t b8;
    BSFixedString_141c9bc00 str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_141c9bc00* BSFixedString_ctor(BSResource::BSFixedString_141c9bc00* dst, const char* src);
BSResource::BSFixedString_141c9bc00* BSFixedString_ctor_3(BSResource::BSFixedString_141c9bc00* dst, const BSResource::BSFixedString_141c9bc00* src);
void BSFixedString_dtor(BSResource::BSFixedString_141c9bc00* str);
bool BSResource_Streamer_Request(void* streamer, BSResource::Entry_141c9bc00* entry, uint32_t prio, const BSResource::CArgs_141c9bc00* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue(void* db, BSResource::Entry_141c9bc00* entry, const BSResource::CArgs_141c9bc00* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase_141c9bc00 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_141c9bc00* apEntry, uint32_t auiPriority, const CArgs_141c9bc00& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x141c9bc00
uint32_t EntryDBBase_141c9bc00::QueueToStreamer(const char* apPath, Entry_141c9bc00* apEntry, uint32_t auiPriority, const CArgs_141c9bc00& arArgs) {
    BSFixedString_141c9bc00 tmp;
    BSFixedString_141c9bc00* pTmp = BSFixedString_ctor(&tmp, apPath);

    CArgs_141c9bc00 local;
    local.f0 = arArgs.f0;
    local.b4 = arArgs.b4;
    local.b5 = arArgs.b5;
    local.b6 = arArgs.b6;
    local.b7 = arArgs.b7;
    local.b8 = arArgs.b8;
    BSFixedString_ctor_3(&local.str, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!BSResource_Streamer_Request(kStreamer, apEntry, auiPriority, &local)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter(this, minPrio, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&local.str);
    return res;
}

} // namespace BSResource
}   // namespace f4m_141c9bc00

// @f4 0x141c9bd20
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::RegisterAt   bsresourceentrydb.h:1127
namespace f4m_141c9bd30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x20];
    Object5* m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1(void*);
    int m8; // +0x8
};


void* BSResource_RHandleType_op_assign(void*, Object2*);
void* BSResource_EntryDBBaseUtil_PostDemandEntryAction(Object2*);
Object2* BSResource_REntryCache_AcquireFresh(void*, void*, void*, void*);

int BSResource_EntryDBBase_RegisterAt(Object* arNameID, void* arData, Object3* arResult, void* apArg1)
{
    Object2* result = (Object2*)(BSResource_REntryCache_AcquireFresh(&arNameID->m80, arData, arResult, apArg1));
    BSResource_RHandleType_op_assign(apArg1, result);
    if ((void*)result->m20 != (void*)arResult->m0)
    {
        void* value5 = arResult->m0;
        Object5* value6 = result->m20;
        if (arResult->m0 != 0)
        {
            void* value3 = result->m20;
            void* value4 = arResult->m0;
            _InterlockedIncrement((long*)&arResult->m0->m8);
            value5 = value4;
            value6 = (Object5*)value3;
        }
        result->m20 = (Object5*)value5;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m8);
            if (count0 == 0)
            {
                value6->vf1(value5);
            }
        }
    }
    BSResource_EntryDBBaseUtil_PostDemandEntryAction(result);
    return 0;
}
}   // namespace f4m_141c9bd30

// @f4 0x141c9bd90
// BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>::ReplicateIfAvailable   bsresourceentry.h:207
namespace f4m_141c9bda0 {
class NiTexture_141c9bda0;

template <class T>
struct BSTAtomicValue_141c9bda0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_141c9bda0
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_141c9bda0* ReplicateIfAvailable();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_141c9bda0<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x141c9bda0
EntryTexture_141c9bda0* EntryTexture_141c9bda0::ReplicateIfAvailable()
{
    EntryTexture_141c9bda0* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace f4m_141c9bda0

// @f4 0x141c9bde0
// BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>::ReplicateIfAvailableOrBusy   bsresourceentry.h:223
namespace f4m_141c9bdf0 {
namespace BSTextureDB { struct DBTraits; }
class NiTexture;
template<class T> class NiPointer;

namespace BSResource {

    inline unsigned int CompareExchange(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
    {
        return _InterlockedCompareExchange(&arDest, auiNew, auiOld);
    }

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class T_CArgs>
    class Entry {
     public:
        enum {
            STATE_MASK = 0x70000000
        };

        Entry* ReplicateIfAvailableOrBusy();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x141c9bdf0
template <>
BSResource::Entry<NiPointer<NiTexture>,
                  BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                            BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>*
BSResource::Entry<NiPointer<NiTexture>,
                  BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                            BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace f4m_141c9bdf0

// @f4 0x141c9be30
// BSResource::EntryDB<BSTextureDB::DBTraits>::Request   bsresourceentrydb.h:1429
namespace f4m_141c9be40 {
struct ResourceManager;
struct ResourceLoader;
struct ResourceName;
struct ResourceHandle;
struct LoadContext;

enum LoadResult
{
    LoadRequiresNotification = 6
};

extern void (*DAT_1436d8c38)();

LoadResult BSResource_EntryDBBase_Request(ResourceLoader* loader, void* owner, const ResourceName* name,
                        ResourceHandle* result, bool create, uint32_t flags, LoadContext* context);

LoadResult BSResource_EntryDB_Request(ResourceManager* manager, const ResourceName* name, ResourceHandle* result,
                        bool create, uint32_t flags, LoadContext* context)
{
    ResourceLoader* loader = reinterpret_cast<ResourceLoader*>(reinterpret_cast<char*>(manager) + 0x100);
    LoadResult status = BSResource_EntryDBBase_Request(loader, 0, name, result, create, flags, context);
    if (status == LoadRequiresNotification)
        DAT_1436d8c38();
    return status;
}
}   // namespace f4m_141c9be40

// @f4 0x141c9be80
// BSResource::EntryDB<BSTextureDB::DBTraits>::Request   bsresourceentrydb.h:1457
namespace f4m_141c9be90 {
struct Token_141c9be90 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_141c9be90 {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*DAT_1436d8c38)();

Token_141c9be90* BSResource_ID_ctor(Token_141c9be90* output);
int BSResource_EntryDBBase_Request(void* inner, void* first, Token_141c9be90* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int BSResource_EntryDB_Request_2(Owner_141c9be90* owner, void* first, void* second, uint8_t flag, uint32_t count, uint64_t value)
{
    Token_141c9be90 token;
    int result = BSResource_EntryDBBase_Request(owner->inner, first, BSResource_ID_ctor(&token), second, flag, count, value);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_141c9be90

// @f4 0x141c9bf10
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_141c9bf20 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_2(void* table, void* key, void*** ref);
void BSResource_RHandleType_op_assign(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = BSResource_REntryCache_Acquire(container->sub_80, key, &BSResource_REntryCache_NoOpFunctor);
    } else {
        item = BSResource_REntryCache_AcquireIfExist(container->sub_80, key);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_2(container->sub_80, key, &handleRef);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_RequestEntry(container, arg, item, slot, number, extra);
}
}   // namespace f4m_141c9bf20

// @f4 0x141c9c010
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::Request   bsresourceentrydb.h:1001
namespace f4m_141c9c020 {
void BSResource_EntryDBBase_Request(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void BSResource_EntryDBBase_Request_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	BSResource_EntryDBBase_Request(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, (unsigned int)auiArg4, auiArg5);
}
}   // namespace f4m_141c9c020

// @f4 0x141c9c040
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::Request   bsresourceentrydb.h:1020
namespace f4m_141c9c050 {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* BSResource_ID_ctor(Local* local);

void BSResource_EntryDBBase_Request(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void BSResource_EntryDBBase_Request_3(Object* object, void* source, void* context, bool flag, uint32_t value, uint64_t extra)
{
    Local local;
    BSResource_EntryDBBase_Request(object, source, BSResource_ID_ctor(&local), context, flag, value, extra);
}
}   // namespace f4m_141c9c050

// @f4 0x141c9c1d0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_141c9c1e0 {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_op_assign(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, key, &status, value);
    BSResource_RHandleType_op_assign(other, key);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_141c9c1e0

// @f4 0x141c9c260
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:478
namespace f4m_141c9c270 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace TextureStreaming {

enum { RequestCapacity = 1024, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue;
extern StreamRequest* BSTIntrusiveRBTree_Search(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][24];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BSTextureDB entry database forwards its load-priority merge
// to this streamer.
void BSResource_Streamer_Reschedule(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList(queue, &discard.head);
}

} // namespace TextureStreaming
}   // namespace f4m_141c9c270

// @f4 0x141c9c650
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:311
namespace f4m_141c9c660 {
struct TreeNode_141c9c660 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_141c9c660* next;
};

struct NodePtr_141c9c660 {
    TreeNode_141c9c660* p;
    NodePtr_141c9c660(TreeNode_141c9c660* x) : p(x) {}
    NodePtr_141c9c660(const NodePtr_141c9c660& o) : p(o.p) {}
};

extern TreeNode_141c9c660 BSResource_StreamerTraits_MaxKeyValue;
extern "C" void BSTIntrusiveRBTree_Insert(void* tree, TreeNode_141c9c660* node, TreeNode_141c9c660** outInserted);

struct Owner_141c9c660 {
    uint8_t headerBlock[0x22488];
    void* treeRoot;
    TreeNode_141c9c660* minNode;
};

static inline bool KeyLess_141c9c660(const TreeNode_141c9c660* a, const TreeNode_141c9c660* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x22488)
void SpliceListToTree_141c9c660(Owner_141c9c660* owner, TreeNode_141c9c660** listHead) {
    TreeNode_141c9c660* node = *listHead;
    while (node != 0) {
        TreeNode_141c9c660* next = node->next;
        NodePtr_141c9c660 curMin = owner->minNode ? NodePtr_141c9c660(owner->minNode) : NodePtr_141c9c660(&BSResource_StreamerTraits_MaxKeyValue);
        if (KeyLess_141c9c660(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_141c9c660* inserted;
        BSTIntrusiveRBTree_Insert(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_141c9c660

// @f4 0x141c9c710
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>    bstintrusiverbtree.h:349
namespace f4m_141c9c720 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_141c9c720

// @f4 0x141c9c880
// BSTextureDB::`anonymous namespace'::NiTextureDBForwarded::SetTexture   bstexturedb.cpp:35
namespace f4m_141c9c890 {
extern void BSTextureDB_SetTexture(void* value);

void BSTextureDB_NiTextureDBForwarded_SetTexture(void*, void* value)
{
    BSTextureDB_SetTexture(value);
}
}   // namespace f4m_141c9c890

// @f4 0x141c9c890
// NiTexture::SetWantState   nitexture.h:121
namespace f4m_141c9c8a0 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
};



void NiTexture_SetWantState(Object* apThis, unsigned int auiArg1)
{
	apThis->u18 = apThis->u18 & 0xfffffff8;
	apThis->u18 = apThis->u18 | ((unsigned int)auiArg1 & 7);
}
}   // namespace f4m_141c9c8a0

// @f4 0x141c9c8a0
// ITextureDB::Uninstall   nitexture.h:70
namespace f4m_141c9c8b0 {
extern void* ITextureDB_pHandler;

void ITextureDB_Uninstall()
{
    ITextureDB_pHandler = 0;
}
}   // namespace f4m_141c9c8b0

// @f4 0x141c9c8b0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:342
namespace f4m_141c9c8c0 {
void BSTIntrusiveRBTree_Remove(void* object);

struct Owner_141c9c8c0 {
    char unk00000[0x22490];
    void* current;  // 22490
};

// src: reasoned; replaces the current object when it is the old one, then BSTIntrusiveRBTree_Remove on the old one. Name unknown.
void BSResource_Streamer_UnscheduleRequest(Owner_141c9c8c0* owner, void* old, void* replacement)
{
    if (old == owner->current) {
        owner->current = replacement;
    }
    BSTIntrusiveRBTree_Remove(old);
}
}   // namespace f4m_141c9c8c0

// @f4 0x141c9c8d0
// BSResource::EntryDB<BSTextureDB::DBTraits>::UserFlush   bsresourceentrydb.h:1377
namespace f4m_141c9c8e0 {
// Returns a null pointer.
void *BSResource_EntryDB_UserFlush()
{
    return 0;
}
}   // namespace f4m_141c9c8e0

// @f4 0x141c9c8e0
// BSResource::EntryDB<BSTextureDB::DBTraits>::WaitFor   bsresourceentrydb.h:1551
namespace f4m_141c9c8f0 {
extern void BSResource_EntryDBBase_OnWaitForEntry(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t BSResource_EntryDB_WaitFor(int64_t argument1, int64_t *argument2, uint64_t argument3, uint64_t argument4)
{
  int64_t value1;
  uint32_t value2;

  value1 = *argument2;
  value2 = 1;
  if (value1 != 0) {
    BSResource_EntryDBBase_OnWaitForEntry((uint64_t)(argument1 + 0x100), (uint64_t)value1, (uint64_t)argument3, (uint64_t)argument4, (uint64_t)argument1);
    uint32_t kind = *(uint32_t *)(value1 + 0xc) & 0x70000000;
    if (kind == 0x30000000 || kind == 0x40000000) {
      value2 = 0;
    }
  }
  return value2;
}
}   // namespace f4m_141c9c8f0
