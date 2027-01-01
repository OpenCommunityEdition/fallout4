#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400382a0
// BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllocator>::ConstructItems<DynamicIdleDataSingletonHelper::FileInfo const &>   bstarray.inl:1352
namespace f4m_1400382a0 {
// BSTArray_ConstructItems: fills a run of slots of an array of string pairs with copies of one pair, building each copy in
// place. BSFixedString's copy constructor is bound by name; the pair and the array are private stand-ins in own
// words.

class BSFixedString  // src: symbol map
{
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

struct StringPair
{
    BSFixedString first;
    BSFixedString second;
};

struct StringPairArray
{
    void BSTArray_ConstructItems(uint32_t start, uint32_t count, const StringPair& value);

    StringPair* entries;
};

void StringPairArray::BSTArray_ConstructItems(uint32_t start, uint32_t count, const StringPair& value)
{
    StringPair* slot = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        new (&slot[i]) StringPair(value);
}
}   // namespace f4m_1400382a0

// @f4 0x140038300
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::DirectoryForEachStream<<lambda_b2734f835c468cebb533b29b4437f3ef> >   bsresourceentrydb.h:1029
namespace f4m_140038300 {
// src: PC_PDB_2019 0x140038300
// BSResource::EntryDBBase<EntryDBTraits<BShkbHkxDB::DBTraits,EntryDB<BShkbHkxDB::DBTraits>>>::DirectoryForEachStream,
// instantiated with the DynamicIdleDataSingleton.cpp lambda that loads every animation-data file of a directory
// except one and adds its names to the lookup (the functor below stands in for that lambda).

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1
    };

    class FileID
    {
    public:
        FileID() : uiFile(0), uiExt(0) {}
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        ID() : uiDir(0) {}
        ID(unsigned int auiFile, unsigned int auiExt, unsigned int auiDir) : FileID(auiFile, auiExt), uiDir(auiDir) {}

        unsigned int uiDir;
    };

    class Stream
    {
    public:
        virtual ~Stream();

        unsigned int uiPad08;
        unsigned int uiFlags;  // reference count lives in the bits above 0xFFF
    };

    namespace SDirectory2
    {
        class Cursor;
        struct ReaderHandlePolicy;
    }
}

void SDirectory2_HandlePolicy_ReleaseReader(BSResource::SDirectory2::Cursor* apCursor);  // SDirectory2 reader policy release

template <>
class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        BSResource::Stream* pStream = pObject;
        if (pStream)
        {
            unsigned int uiCur = pStream->uiFlags;
            unsigned int uiExpected;
            unsigned int uiNew;
            do
            {
                uiExpected = uiCur;
                uiNew = uiCur - 0x1000;
                uiCur = (unsigned int)_InterlockedCompareExchange((long*)&pStream->uiFlags, (long)uiNew, (long)uiExpected);
            } while (uiCur != uiExpected);
            if (!(uiNew & 0xFFFFF000))
                delete pStream;
        }
    }

    BSResource::Stream* pObject;
};

template <>
class BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>
{
public:
    ~BSTSmartPointer() { SDirectory2_HandlePolicy_ReleaseReader(pObject); }

    BSResource::SDirectory2::Cursor* pObject;
};

namespace BSResource
{
    namespace SDirectory2
    {
        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Goto(Cursor& arCursor, const ID& arID);
        bool Next(Cursor& arCursor, ID& arID, BSTSmartPointer<Stream>& arStream);
    }
}

class BSFixedString;
struct BSTObjectArenaScrapAlloc;

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena;

template <>
class BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> : public BSTObjectArenaScrapAllocBase
{
public:
    struct Page;

    BSTObjectArena() :
        pHead(0), ppTail(&pHead), pFreePages(0), pBegin(0), pEnd(0), pCurrentPage(0), uiSize(0)
    {
    }
    ~BSTObjectArena();

    Page* pHead;
    Page** ppTail;
    Page* pFreePages;
    BSFixedString* pBegin;
    BSFixedString* pEnd;
    Page* pCurrentPage;
    unsigned int uiSize;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> FixedStringArena;

class DynamicIdleDataSingletonHelper
{
public:
    void AddFilesToLookup(const FixedStringArena& arFiles);
};

// `anonymous namespace'::LoadDataFromFile
bool LoadDataFromFile_f(BSTSmartPointer<BSResource::Stream>& arStream, FixedStringArena& arFiles);

struct AddIdleFilesFunctor
{
    void operator()(const BSResource::ID& arID, BSTSmartPointer<BSResource::Stream>& arStream) const
    {
        if (((unsigned long long)arID.uiExt << 32 | arID.uiFile) !=
            ((unsigned long long)pSkipFile->uiExt << 32 | pSkipFile->uiFile))
        {
            FixedStringArena files;
            LoadDataFromFile_f(arStream, files);
            pHelper->AddFilesToLookup(files);
        }
    }

    const BSResource::FileID* pSkipFile;
    DynamicIdleDataSingletonHelper* pHelper;
};

class HkxEntryDBBase
{
public:
    BSResource::ErrorCode BSResource_EntryDBBase_DirectoryForEachStream(unsigned int auiDirectoryID, const AddIdleFilesFunctor& arFunctor);
};

BSResource::ErrorCode HkxEntryDBBase::BSResource_EntryDBBase_DirectoryForEachStream(unsigned int auiDirectoryID, const AddIdleFilesFunctor& arFunctor)
{
    BSResource::ID id;
    BSTSmartPointer<BSResource::Stream> spstream;
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> reader = BSResource::SDirectory2::GetReader();
    BSResource::ErrorCode hr = BSResource::EC_NOT_EXIST;
    BSResource::ID dir(0, 0, auiDirectoryID);
    BSResource::SDirectory2::Goto(*reader.pObject, dir);
    while (BSResource::SDirectory2::Next(*reader.pObject, id, spstream) && id.uiDir == auiDirectoryID)
    {
        arFunctor(id, spstream);
        hr = BSResource::EC_NONE;
    }
    return hr;
}
}   // namespace f4m_140038300

// @f4 0x140038db0
// DynamicIdleDataSingletonHelper::DynamicIdleDataSingletonHelper   dynamicidledatasingleton.cpp:74
namespace f4m_140038db0 {
class DynamicIdleDataSingletonHelper;
extern DynamicIdleDataSingletonHelper* DAT_1458cede0;
template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Op> struct BSTSDMTraits {typedef T Object;typedef Op Allocator;};
template<class Traits> struct BSTSingletonSDMBase : public Traits, public Traits::Allocator { BSTSingletonSDMBase() { DAT_1458cede0=static_cast<typename Traits::Object*>(this); } };
template<class T,template<class> class Operation> struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T,Operation<T> > > {};
struct AnimationDataSetupEvent; struct AnimationDataCleanupEvent;
template<class T> class BSTEventSink {public: virtual ~BSTEventSink();};
template<class T> class BSTEventSource {public: void RegisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {
template<class T> struct EventSource {unsigned char lifetimeState[16];BSTEventSource<T> Source;};
}
extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* DAT_1458cec78;
extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* DAT_1458cec80;
extern char* DAT_1458cec18;
extern char DAT_1458cec90,DAT_1458ced00;
BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* BSTGlobalEvent_EventSource_ctor(void*,void*);
BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* BSTGlobalEvent_EventSource_ctor_2(void*,void*);
extern char DAT_1436cdb7c[];
class IdleDirectoryMap {
public:
    IdleDirectoryMap():uiSize(0),uiFree(0),uiLastFree(0),pTerminator(DAT_1436cdb7c),pTable(0){}
    unsigned char traits[12];
    unsigned int uiSize,uiFree,uiLastFree;
    const void* pTerminator;
    void* allocator;
    void* pTable;
};
class BSReadWriteLock {public: BSReadWriteLock(); unsigned int uiWriterThread;volatile unsigned int uiLock;};
class DynamicIdleDataSingletonHelper : public BSTSingletonSDM<DynamicIdleDataSingletonHelper,BSTSingletonSDMOpStaticBuffer>,public BSTEventSink<AnimationDataSetupEvent>,public BSTEventSink<AnimationDataCleanupEvent> {
public:
    DynamicIdleDataSingletonHelper();
    virtual ~DynamicIdleDataSingletonHelper();
    IdleDirectoryMap DirectoryToFileLookup;
    BSReadWriteLock DataLock;
};
// src: PC_PDB_2019 0x140038db0
DynamicIdleDataSingletonHelper::DynamicIdleDataSingletonHelper():DataLock() {
    if(!DAT_1458cec78) DAT_1458cec78=BSTGlobalEvent_EventSource_ctor(&DAT_1458cec90,DAT_1458cec18+16);
    DAT_1458cec78->Source.RegisterSink(this);
    if(!DAT_1458cec80) DAT_1458cec80=BSTGlobalEvent_EventSource_ctor_2(&DAT_1458ced00,DAT_1458cec18+16);
    DAT_1458cec80->Source.RegisterSink(this);
}


}   // namespace f4m_140038db0

// @f4 0x140039320
// DynamicIdleDataSingletonHelper::~DynamicIdleDataSingletonHelper   dynamicidledatasingleton.cpp:80
namespace f4m_140039320 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct ArrayStorage;
void DestroyArrayStorage(ArrayStorage* apStorage);

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);
};

class AnimationDataSetupEventSource
{
public:
    char pad00[0x10];
    BSTEventSource<AnimationDataSetupEvent> Source;
};

class AnimationDataCleanupEventSource
{
public:
    char pad00[0x10];
    BSTEventSource<AnimationDataCleanupEvent> Source;
};

extern AnimationDataSetupEventSource* DAT_1458cec78;
extern AnimationDataCleanupEventSource* DAT_1458cec80;
extern void* DAT_1458cede0;

template <class T>
struct BSTSingletonSDMBase
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    ~BSTSingletonSDMOpStaticBuffer() { DAT_1458cede0 = 0; }
};

template <class T, class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<T>, public Op
{
};

struct BSTScatterTableBaseStub;
void BSTScatterTableBase_dtor(BSTScatterTableBaseStub* apTable);

template <class Entry>
class BSTScatterTableBase
{
public:
    ~BSTScatterTableBase() { BSTScatterTableBase_dtor((BSTScatterTableBaseStub*)this); }

    __forceinline void ClearAndDelete()
    {
        Entry* pEntry = pEntries;
        if (pEntry)
        {
            unsigned int uiCount = uiCapacity;
            if (uiCount)
            {
                do
                {
                    --uiCount;
                    if (pEntry->pNext)
                    {
                        delete pEntry->value;
                        pEntry->pNext = 0;
                    }
                    ++pEntry;
                } while (uiCount);
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;  // 04
    unsigned int uiFree;      // 08
    unsigned int uiGood;      // 0c
    Entry* pSentinel;         // 10
    void* pAllocator;         // 18
    Entry* pEntries;          // 20
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    __forceinline void ClearAndDelete() { kTable.ClearAndDelete(); }

    unsigned __int64 uiPad00;
    BSTScatterTableBase<Entry> kTable;  // 08
};

class DynamicIdleDataSingletonHelper : public BSTSingletonSDM<DynamicIdleDataSingletonHelper, BSTSingletonSDMOpStaticBuffer<DynamicIdleDataSingletonHelper> >,
                                       public BSTEventSink<AnimationDataSetupEvent>,
                                       public BSTEventSink<AnimationDataCleanupEvent>
{
public:
    virtual ~DynamicIdleDataSingletonHelper();

    struct FileInfo
    {
        char pad00[0x10];
    };

    struct FileInfoArray
    {
        ~FileInfoArray() { DestroyArrayStorage((ArrayStorage*)this); }

        void operator delete(void* apMemory)
        {
            MemoryManager::GetSingleton().Deallocate(apMemory, false);
        }

        char pad00[0x18];
    };

    BSTHashMap<unsigned int, FileInfoArray*> DirectoryToFileLookup;  // 18
    unsigned int DataLock[2];                                       // 48
};

// src: PC_PDB_2019 0x140039320
DynamicIdleDataSingletonHelper::~DynamicIdleDataSingletonHelper()
{
    if (DAT_1458cec78)
    {
        DAT_1458cec78->Source.UnregisterSink(this);
    }
    if (DAT_1458cec80)
    {
        DAT_1458cec80->Source.UnregisterSink(this);
    }
    DirectoryToFileLookup.ClearAndDelete();
}
}   // namespace f4m_140039320

// @f4 0x14003a230
// BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14003a230 {
struct BSFixedString { ~BSFixedString(); void* data; };
struct StringPair_14003a230 { BSFixedString key; BSFixedString value; };
struct StringPairArray_14003a230 { StringPair_14003a230* data; void DestroyRange(uint32_t index, uint32_t count); };
void StringPairArray_14003a230::DestroyRange(uint32_t index, uint32_t count) { StringPair_14003a230* p = data + index; for (uint32_t i = 0; i < count; i++) p[i].~StringPair_14003a230(); }
}   // namespace f4m_14003a230

// @f4 0x14003a3c0
// DynamicIdleDataSingletonHelper::GetFilePath   dynamicidledatasingleton.cpp:115
namespace f4m_14003a3c0 {
class BSReadWriteLock;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, void *arFunctor, unsigned auiReserveSize, unsigned auiElemSize);
extern const void *DAT_142c49db8[];

class BSAutoReadLock {
public:
  BSReadWriteLock *pLock;
  explicit BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { BSReadWriteLock_LockForRead(pLock); }
  ~BSAutoReadLock() {
    if (pLock)
      BSReadWriteLock_UnlockRead(pLock);
  }
};

namespace BSResource {
struct ID {
  unsigned uiFile;
  unsigned uiExt;
  unsigned uiDir;
  ID(const char *apPath);
};
}

class BSFixedString {
public:
  ~BSFixedString();
  const char *data;
};

class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate();
};
struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  static void DestructItems(T *apItems, unsigned auiCount) {
    for (unsigned i = 0; i < auiCount; ++i)
      apItems[i].~T();
  }
  explicit BSScrapArray(unsigned auiReserve) {
    BSTArrayBase_ctor(this);
    ScrapFunctor functor = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, &functor, auiReserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      DestructItems(static_cast<T *>(data), size);
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

template <class T> struct Slot {
  unsigned key;
  T value;
  Slot *next;
};
template <class T> struct Table {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  Slot<T> *sentinel;
  void *allocator;
  Slot<T> *entries;
  __forceinline Slot<T> *find(unsigned key) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    Slot<T> *match = 0;
    if (entries) {
      Slot<T> *iter = entries + ((capacity - 1) & hash);
      if (iter && iter->next) {
        do {
          if (iter->key == key) {
            match = iter;
            break;
          }
          iter = iter->next;
        } while (iter && iter != sentinel);
      }
    }
    return match;
  }
  __forceinline bool get(unsigned key, T &out) const {
    Slot<T> *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
};

class TESObjectREFR;
template <unsigned N> class BSStaticStringT {
public:
  char *pString;
  unsigned short usLen, usMax;
};
extern bool DynamicIdleDataSingleton_GetRandomFileName(TESObjectREFR &arActor, BSScrapArray<BSFixedString> &arRandomFilenameA, BSStaticStringT<260> &arOutPath);
extern BSStaticStringT<260> &BSStringT_op_add(BSStaticStringT<260> *self, const char *apString);

class DynamicIdleDataSingletonHelper {
public:
  struct FileInfo;
  struct FileArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
  struct CollectNames {
    BSScrapArray<BSFixedString> &rNames;
    explicit CollectNames(BSScrapArray<BSFixedString> &arNames) : rNames(arNames) {}
  };
  void *sinks[3];
  void *mapHeader;
  Table<FileArray *> DirectoryToFileLookup;
  char DataLock[8];
  bool GetFilePath(const char *apDirectory, TESObjectREFR &arActor, BSStaticStringT<260> &arOutPath) const;
};
extern void BSTArray_ForEach(DynamicIdleDataSingletonHelper::FileArray *self, const DynamicIdleDataSingletonHelper::CollectNames &arFunctor);

// src: PC_PDB_2019 0x14003a3c0
bool DynamicIdleDataSingletonHelper::GetFilePath(const char *apDirectory, TESObjectREFR &arActor,
                                                 BSStaticStringT<260> &arOutPath) const {
  BSAutoReadLock lock((BSReadWriteLock *)DataLock);
  BSResource::ID sdir(apDirectory);
  bool result = false;
  FileArray *pFiles = 0;
  if (DirectoryToFileLookup.get(sdir.uiDir, pFiles) && pFiles && pFiles->size) {
    BSScrapArray<BSFixedString> randomAnimA(pFiles->size);
    BSTArray_ForEach(pFiles, CollectNames(randomAnimA));
    result = DynamicIdleDataSingleton_GetRandomFileName(arActor, randomAnimA, arOutPath);
    BSStringT_op_add(&arOutPath, ".hkx");
  }
  return result;
}
}   // namespace f4m_14003a3c0
