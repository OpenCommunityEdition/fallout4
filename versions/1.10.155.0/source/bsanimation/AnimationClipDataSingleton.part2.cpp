#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include "BSReadWriteLock.h"
#include "BSTEventSource.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <string.h>
#include <cstdlib>
#include <cstring>
#include <utility>

// @f4 0x14160e040
// AnimationClipDataSingleton::AnimationClipDataSingleton   animationclipdatasingleton.cpp:187
namespace f4m_14160e050 {
struct _FILETIME
{
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}

struct SubgraphIdentifier
{
    SubgraphIdentifier(unsigned __int64 aulIdentifier);
    unsigned __int64 ulIdentifier;
};

namespace BSResource
{
    // Layout: base FileID (uiFile, uiExt; names are guesses) plus uiDir (pdb).
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        ID(const char* apPath);
        unsigned int uiDir;
    };

    enum ErrorCode
    {
        kErrorNone = 0   // name is a guess
    };

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual void UnknownVirtual08() = 0;   // slot not named by the map
        virtual void UnknownVirtual10() = 0;  // slot not named by the map

        // Game copy: 0x14002e780.
        void Close()
        {
            long lOld;
            do
            {
                lOld = flags;
            } while (_InterlockedCompareExchange(&flags, lOld & ~0xE, lOld) != lOld);
            UnknownVirtual10();
        }

        void DecRef()
        {
            long observed = flags;
            long previous, next;
            do {
                previous = observed;
                next = previous - 0x1000;
                observed = _InterlockedCompareExchange(&flags, next, previous);
            } while (observed != previous);
            if ((next & 0xfffff000) == 0)
                delete this;
        }

        uint32_t uiTotalSize;   // name is a guess
        long flags;
    };

    class Stream : public StreamBase {};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSResource
{
    ErrorCode GetStream(const ID& arID, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream);
}

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream,
                             bool abUnknown1, bool abUnknown2);
    virtual ~BSResourceNiBinaryStream();
    unsigned int GetLine(char* apBuffer, unsigned int auiMaxLength, int aiDelimiter);

    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

class BSReadWriteLock
{
public:
    BSReadWriteLock();
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;          // name is a guess
    volatile unsigned int uiLockCount;    // name is a guess
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator
{
    uint64_t uiUnknown08;   // meaning unknown
};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

extern const uint32_t DAT_14382b06c;   // deadbeef (table end marker)
extern const uint32_t DAT_14382b070;   // deadbeef (table end marker)
extern const uint32_t DAT_14382b074;   // deadbeef (table end marker)

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    friend class AnimationClipDataSingleton;
protected:
    void ReserveImpl(unsigned int auiCount);
public:
    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, template <class, class> class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef typename Table<K, V>::type table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    BSTHashMapBase(const uint32_t* apTerminator)
    {
        this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
        this->pTerminator = (typename Traits::table_type::entry_type*)apTerminator;
        this->pTable = 0;
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table> >
{
public:
    BSTHashMap(const uint32_t* apTerminator) : BSTHashMapBase<BSTHashMapTraits<K, V, Table> >(apTerminator) {}
};

// BSTEventSource / global event plumbing (as in the sibling helper constructor 0x1416e8830).
template <class T> class BSTEventSource;

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,   // names are guesses
    BSEventNotifyControl_Stop = 1
};

template <class T>
class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<T>* apSink);
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    BSTSingletonSDM();
};

class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent>
{
public:
    virtual ~BSTGlobalEvent();
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};
    KillSDMEventSource killSDMEventSource;   // name is a guess

    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T> >
    {
    public:
        explicit EventSource(KillSDMEventSource* apKillSource);
        virtual BSEventNotifyControl ProcessEvent(const KillSDMEvent& arEvent, BSTEventSource<KillSDMEvent>* apSource);
        BSTEventSource<T> source;
    };
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;
struct LoadedGraphData;
class BoundAnimationData;
struct SubgraphClipData;

extern BSTGlobalEvent* DAT_1458cec18;   // BSTGlobalEvent::pinstanceS
extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* DAT_1458cec78;     // EventSource<AnimationDataSetupEvent>::pinstanceS
extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* DAT_1458cec80;   // EventSource<AnimationDataCleanupEvent>::pinstanceS
extern char DAT_1458cec90[];   // EventSource<AnimationDataSetupEvent> cBuffer
extern char DAT_1458ced00[];   // EventSource<AnimationDataCleanupEvent> cBuffer
extern BSFixedString SingleAnimationFilenameSC_f;   // SingleAnimationFilenameSC

class AnimationClipDataSingleton : public BSTEventSink<AnimationDataSetupEvent>,
                                   public BSTEventSink<AnimationDataCleanupEvent>,
                                   public BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    AnimationClipDataSingleton();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent& arEvent, BSTEventSource<AnimationDataSetupEvent>* apSource);
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent& arEvent, BSTEventSource<AnimationDataCleanupEvent>* apSource);

private:
    bool ReadClipGeneratorDataHelper(BSResourceNiBinaryStream& arStream, const _FILETIME& arFileTime, bool abUnknown);
    bool ReadSubgraphDataHelper(BSResourceNiBinaryStream& arStream, const SubgraphIdentifier& arIdentifier,
                                const _FILETIME& arFileTime, bool abUnknown1, bool abUnknown2, bool abUnknown3);

protected:
    BSTHashMap<BSFixedString, const LoadedGraphData*, BSTDefaultScatterTable> mClipGeneratorData;
    BSTHashMap<BSFixedString, BoundAnimationData*, BSTDefaultScatterTable> mAnimationOffsetData;
    BSTHashMap<SubgraphIdentifier, SubgraphClipData*, BSTDefaultScatterTable> mSubgraphData;
    BSReadWriteLock ClipDataSingletonLock;
};

extern AnimationClipDataSingleton* DAT_1458d0770;   // AnimationClipDataSingleton::pinstanceS

template <>
inline BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM()
{
    DAT_1458d0770 = static_cast<AnimationClipDataSingleton*>(this);
}

// src: PC_PDB_2019 0x14160e050
AnimationClipDataSingleton::AnimationClipDataSingleton()
    : mClipGeneratorData(&DAT_14382b06c), mAnimationOffsetData(&DAT_14382b070), mSubgraphData(&DAT_14382b074)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(ClipDataSingletonLock);

    {
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spsingleFileStream;
        BSResource::ID id(SingleAnimationFilenameSC_f.QString());
        if (BSResource::GetStream(id, spsingleFileStream) == BSResource::kErrorNone)
        {
            BSResourceNiBinaryStream dataFile(spsingleFileStream, false, true);
            char readData[1024];   // line buffer; GetLine is passed this size
            _FILETIME emptyFileTime;

            dataFile.GetLine(readData, 1024, '\n');
            BSStringUtilities::Rstrip(readData);
            unsigned int uiClipCount = atoi(readData);
            mClipGeneratorData.ReserveImpl(uiClipCount);
            for (unsigned int i = 0; i < uiClipCount; ++i)
            {
                dataFile.GetLine(readData, 1024, '\n');
                ReadClipGeneratorDataHelper(dataFile, emptyFileTime, true);
            }

            dataFile.GetLine(readData, 1024, '\n');
            BSStringUtilities::Rstrip(readData);
            unsigned int uiSubgraphCount = atoi(readData);
            mSubgraphData.ReserveImpl(uiSubgraphCount);
            for (unsigned int i = 0; i < uiSubgraphCount; ++i)
            {
                dataFile.GetLine(readData, 1024, '\n');
                SubgraphIdentifier subgraphID(_strtoui64(readData, 0, 10));
                ReadSubgraphDataHelper(dataFile, subgraphID, emptyFileTime, true, true, true);
            }

            spsingleFileStream->Close();
        }
    }

    BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* pSetupSource = DAT_1458cec78;
    if (!pSetupSource)
    {
        pSetupSource = new (DAT_1458cec90) BSTGlobalEvent::EventSource<AnimationDataSetupEvent>(&DAT_1458cec18->killSDMEventSource);
        DAT_1458cec78 = pSetupSource;
    }
    pSetupSource->source.RegisterSink(static_cast<BSTEventSink<AnimationDataSetupEvent>*>(this));

    BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* pCleanupSource = DAT_1458cec80;
    if (!pCleanupSource)
    {
        pCleanupSource = new (DAT_1458ced00) BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>(&DAT_1458cec18->killSDMEventSource);
        DAT_1458cec80 = pCleanupSource;
    }
    pCleanupSource->source.RegisterSink(static_cast<BSTEventSink<AnimationDataCleanupEvent>*>(this));
}
}   // namespace f4m_14160e050

// @f4 0x14160e680
// AnimationClipDataSingleton::ProcessEvent   animationclipdatasingleton.cpp:240
namespace f4m_14160e690 {

enum BSEventNotifyControl
{
    kEventContinue = 0,
    kEventStop = 1
};

struct AnimationDataSetupEvent;
namespace BSCRC32 { void GenerateCRC(unsigned int&, uint64_t, unsigned int); }

struct SubgraphIdentifier
{
    uint64_t uiIdentifier;
};

struct SubgraphClipData;

namespace BSResource {
struct ID
{
    ID(const char* path);
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};
}

struct SubgraphArenaPage
{
    SubgraphIdentifier Items[32];
    SubgraphArenaPage* pNext;
};

struct SubgraphArenaIterator
{
    SubgraphIdentifier* pCur;
    SubgraphArenaPage* pPage;

    SubgraphArenaIterator() {}
    SubgraphArenaIterator(SubgraphIdentifier* apCur, SubgraphArenaPage* apPage)
        : pCur(apCur), pPage(apPage)
    {
    }

};

struct SubgraphArena;
struct SubgraphMap;
struct ClipDataDirectoryFunctor;

extern uint8_t* DAT_1438ccfd0;

extern "C"
{
    void* AnimationSystemUtils_GetDirectoryFileID();
    void BSResource_EntryDBBase_DirectoryForEachStream(void* apEntryDB, uint32_t auiDirHash, const ClipDataDirectoryFunctor& arFunctor);
    void AnimationSystemUtils_RetrieveAnimationOffsetSubgraphsWithFiles(SubgraphArena* apArena);
    void BSTObjectArena_dtor(SubgraphArena* apArena);
    bool BSTScatterTableKernel_SetAt(SubgraphMap* apMap, void* apTable, uint32_t auiHash,
                       const SubgraphIdentifier& arKey, SubgraphClipData* const& apValue,
                       uint8_t* apFunctor);
    void BSTScatterTableBase_Rehash(SubgraphMap* apMap);
}

struct BSAutoWriteLock
{
    BSReadWriteLock* pLock;

    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock)
    {
        pLock->LockForWrite();
    }

    ~BSAutoWriteLock()
    {
        if (pLock != nullptr)
            pLock->UnlockWrite();
    }
};

struct SubgraphArena
{
    SubgraphArenaPage* pHead;
    SubgraphArena* pSelf;
    SubgraphArenaPage* pTail;
    uint64_t uiPageCount;
    SubgraphIdentifier* pEnd;
    SubgraphIdentifier* pBegin;
    uint32_t uiSize;

    SubgraphArena()
        : pHead(nullptr)
        , pSelf(this)
        , pTail(nullptr)
        , uiPageCount(0)
        , pEnd(nullptr)
        , pBegin(nullptr)
        , uiSize(0)
    {
    }

    ~SubgraphArena()
    {
        BSTObjectArena_dtor(this);
    }

    SubgraphArenaIterator end() const
    {
        SubgraphIdentifier* pResult = pEnd;
        if (pTail != nullptr && pEnd >= reinterpret_cast<SubgraphIdentifier*>(&pTail->pNext))
        {
            if (pTail->pNext != nullptr)
                pResult = pTail->pNext->Items;
        }
        return SubgraphArenaIterator(pResult, nullptr);
    }

    SubgraphArenaIterator begin() const
    {
        return (pBegin == pEnd) ? end() : SubgraphArenaIterator(pHead != nullptr ? pBegin : nullptr, pHead);
    }
};

struct SubgraphHashPolicy
{
    uint32_t operator()(const SubgraphIdentifier& arKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.uiIdentifier, 0);
        return uiHash;
    }
};

struct SubgraphMap
{
    void* Entries() const { return *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(this) + 0x20); }

    void SetAt(const SubgraphIdentifier& arKey, SubgraphClipData* const& apValue)
    {
        const uint32_t uiHash = SubgraphHashPolicy()(arKey);
        uint8_t noOpFunctor;
        while (!BSTScatterTableKernel_SetAt(this, Entries(), uiHash, arKey, apValue, &noOpFunctor))
        {
            BSTScatterTableBase_Rehash(this);
        }
    }
};

struct AnimationClipDataSingleton
{
    // src: PC_PDB_2019 mSubgraphData at 0x78, scatter table at +8.
    SubgraphMap& SubgraphTable() { return *reinterpret_cast<SubgraphMap*>(reinterpret_cast<char*>(this) + 0x80); }
    BSReadWriteLock& ClipDataSingletonLock() { return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(this) + 0xa8); }

    virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent& arEvent,
                                       BSTEventSource<AnimationDataSetupEvent>* apSource);
};

struct ClipDataDirectoryFunctor
{
    void* pContext;
    AnimationClipDataSingleton* pSingleton;

    ClipDataDirectoryFunctor(void* apContext, AnimationClipDataSingleton* apSingleton)
        : pContext(apContext), pSingleton(apSingleton)
    {
    }
};

// AnimationClipDataSingleton::ProcessEvent
// src: PC_PDB_2019 0x14160e690
BSEventNotifyControl AnimationClipDataSingleton::ProcessEvent(
    const AnimationDataSetupEvent&,
    BSTEventSource<AnimationDataSetupEvent>*)
{
    BSAutoWriteLock lock(ClipDataSingletonLock());

    {
        BSResource_EntryDBBase_DirectoryForEachStream(DAT_1438ccfd0 + 0x100,
                      BSResource::ID("Meshes\\AnimTextData\\ClipGeneratorData\\").uiDir,
                      ClipDataDirectoryFunctor(AnimationSystemUtils_GetDirectoryFileID(), this));
    }

    SubgraphArena animationOffsetSubgraphsWithFileA;
    AnimationSystemUtils_RetrieveAnimationOffsetSubgraphsWithFiles(&animationOffsetSubgraphsWithFileA);

    // Q14: split the start iterator into its two components for page traversal.
    SubgraphArenaIterator start = animationOffsetSubgraphsWithFileA.begin();
    SubgraphIdentifier* cursor = start.pCur;
    SubgraphArenaPage* page = start.pPage;
    SubgraphIdentifier* end = animationOffsetSubgraphsWithFileA.end().pCur;
    if (cursor != end)
    {
        SubgraphClipData* pNullData = nullptr;
        SubgraphMap& map = SubgraphTable();
        do
        {
            map.SetAt(*cursor, pNullData);
            ++cursor;
            if (cursor >= page->Items + 32) {
                page = page->pNext;
                if (page) cursor = page->Items;
            }
        } while (cursor != end);
    }

    return kEventContinue;
}
}   // namespace f4m_14160e690

// @f4 0x14160ed30
// AnimationClipDataSingleton::ContainsSubgraphAndOffsetData   animationclipdatasingleton.cpp:371
namespace f4m_14160ed40 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    long iLock;
};

// Holds a read lock for its scope.  src: PC_PDB_2019 (BSAutoReadLock)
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

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (SubgraphIdentifier: the 8-byte identity of a behavior subgraph)
struct SubgraphIdentifier
{
    bool operator==(const SubgraphIdentifier& arOther) const { return uiID == arOther.uiID; }

    unsigned __int64 uiID;   // 0x00
};

class SubgraphClipData;

// src: PC_PDB_2019 (BSTHashMap<SubgraphIdentifier, SubgraphClipData*>: its capacity at 0x0c, the end marker at 0x18, the entries at 0x28)
class SubgraphClipDataMap
{
public:
    struct Entry
    {
        SubgraphIdentifier kKey;    // 0x00
        SubgraphClipData* pValue;   // 0x08
        Entry* pNext;               // 0x10
    };

    // Copies the key's value out; false when the key has none.
    bool GetAt(const SubgraphIdentifier& arKey, SubgraphClipData*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.uiID, 0);
        const Entry* pEntry = Find(arKey, uiHash);
        const bool bFound = pEntry != 0;
        if (bFound)
            arpValue = pEntry->pValue;
        return bFound;
    }

private:
    const Entry* Find(const SubgraphIdentifier& arKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
            }
        }
        return pFound;
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    char cData10[0x18 - 0x10];
    Entry* pEndMarker;         // 0x18
    char cData20[0x28 - 0x20];
    Entry* pEntries;           // 0x28
};

// src: PC_PDB_2019 (AnimationClipDataSingleton: the clip data by subgraph at 0x78, the lock at 0xa8)
class AnimationClipDataSingleton
{
public:
    bool ContainsSubgraphAndOffsetData(const SubgraphIdentifier& arIdentifier);

    char cData00[0x78];
    SubgraphClipDataMap kSubgraphClipData;   // 0x78
    BSReadWriteLock kLock;                   // 0xa8
};

// Whether clip data was recorded for the subgraph.
// src: PC_PDB_2019 0x14160ed40
bool AnimationClipDataSingleton::ContainsSubgraphAndOffsetData(const SubgraphIdentifier& arIdentifier)
{
    BSAutoReadLock kAutoLock(&kLock);
    SubgraphClipData* pClipData;
    return kSubgraphClipData.GetAt(arIdentifier, pClipData) && pClipData;
}
}   // namespace f4m_14160ed40

// @f4 0x14160eee0
// AnimationClipDataSingleton::RemoveSubgraphAndOffsetData   animationclipdatasingleton.cpp:380
namespace f4m_14160eef0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14160eef0 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

struct AnimationDataCleanupEvent;
struct AnimationDataSetupEvent;
enum BSEventNotifyControl;
template <class TSourceEvent> class BSTEventSource;

namespace BSStringPool
{
    class Entry;
}

class AnimationClipDataSingleton;
class BoundAnimationData;
class LoadedGraphData;
struct SubgraphClipData;

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int auiCRC;
        GenerateCRC(auiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), auiInitialValue);
        return auiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue)
    {
        return CRC(aData, auiInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct SubgraphIdentifier: the constructors, the copy assignment, the comparison and the member)
struct SubgraphIdentifier
{
    SubgraphIdentifier(const unsigned __int64 aulIdentifier);
    SubgraphIdentifier();
    SubgraphIdentifier& operator=(const SubgraphIdentifier& arIdentifier);
    bool operator==(const SubgraphIdentifier& arIdentifier) const { return ulIdentifier == arIdentifier.ulIdentifier; }

    unsigned __int64 ulIdentifier;    // 00
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
    unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the nested functors, HashToEntry and GetAt;
// SetAt is declared only, where the game's copy is)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct AlwaysMatchFunctor
    {
    };

    struct NoOpPreviousValueFunctor
    {
    };

    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }
    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHashValue)
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, auiHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
        TPrevFunc& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, GetAtImpl and the table; Rehash is declared only,
// where the game's copy is)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    ~BSTScatterTableBase() { ClearImpl(true); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor aPreviousValueHandler;
        bool bInserted = this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler);
        while (!bInserted)
        {
            this->Rehash();
            bInserted = this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler);
        }
        return bInserted;
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

    EntryType* pTable;

private:
    template <class TFunctor>
    void KillTable(TFunctor& aKillFunctor, bool abFreeMemory);

    void Rehash();
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
    template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
    THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const
    {
        return this->GetAtImpl(aKey, aValue);
    }

    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue)
    {
        return this->SetAtImpl(aKey, aValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: the member, the constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer: the constructors, the destructor, the assignments and the
// dereference; the count is the pointed-to object's own reference count)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther)
    {
        pPtr = arspOther.pPtr;
        if (arspOther.pPtr)
            arspOther.pPtr->IncRef();
    }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class BoundAnimationData: the base, the destructor and the members; the size, 0x38)
class BoundAnimationData : public BSIntrusiveRefCounted
{
public:
    ~BoundAnimationData();

    uint8_t unknown008[0x10];
    uint8_t unknown018[0x10];
    BSFixedString AnimationFilepath;    // 28
    float Duration;                     // 30
    unsigned char EventCount;           // 34
    bool bBindingsAddedToSingleton;     // 35
    uint8_t unknown036[0x2];
};

// src: PDB 1.10.155 (class template BSTArray: the bases, the constructor, the destructor and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class BSReadWriteLock: LockForWrite, UnlockWrite and the other lock operations, the members; the size, 0x8)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;    // 00
    unsigned int uiLock;            // 04
};

// src: PDB 1.10.155 (struct SubgraphClipData: the constructors, the copy assignment, the members and the size, 0x58)
struct SubgraphClipData
{
    SubgraphClipData(const SubgraphClipData& arCopy);
    SubgraphClipData(const BSFixedString& arRootBehaviorC,
                     BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& rmAnimationToAnimationFilepath,
                     BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& aspBoundAnimHolder,
                     const bool abShouldBePermanent, const bool abBindingsAddedToSingletonC);
    SubgraphClipData& operator=(const SubgraphClipData& arCopy);

    BSFixedString RootBehaviorName;                                                         // 00
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> mAnimationToAnimationFilepath;    // 08
    BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> spBoundAnimHolderA;    // 38
    bool bPermanent;                                                                        // 50
    bool bBindingsAddedToSingleton;                                                         // 51
};

// src: PDB 1.10.155 (struct template BSAutoLockWriteLockPolicy: Lock and Unlock)
template <class TLockObj>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(TLockObj& aLock) { aLock.LockForWrite(); }
    static void Unlock(TLockObj& aLock) { aLock.UnlockWrite(); }
};

// src: PDB 1.10.155 (struct template BSTSDMTraits; the size, 0x1)
template <class TSDMInstance, class TSDMOp>
struct BSTSDMTraits
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer: the constructors, the copy assignment, the destructor; the size, 0x1)
template <class TSDMInstance>
struct BSTSingletonSDMOpStaticBuffer
{
    BSTSingletonSDMOpStaticBuffer(const BSTSingletonSDMOpStaticBuffer<TSDMInstance>&);
    BSTSingletonSDMOpStaticBuffer();
    ~BSTSingletonSDMOpStaticBuffer();
    const BSTSingletonSDMOpStaticBuffer<TSDMInstance>& operator=(const BSTSingletonSDMOpStaticBuffer<TSDMInstance>&);
};

// src: PDB 1.10.155 (class template BSTSingletonSDMBase: the bases, the constructors, the copy assignment and the destructor; the size, 0x1)
template <class TSDMInstance>
struct BSTSingletonSDMBase : public TSDMInstance, private BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>
{
    BSTSingletonSDMBase(const BSTSingletonSDMBase<TSDMInstance>&);
    BSTSingletonSDMBase();
    ~BSTSingletonSDMBase();
    const BSTSingletonSDMBase<TSDMInstance>& operator=(const BSTSingletonSDMBase<TSDMInstance>&);
};

// src: PDB 1.10.155 (class template BSTSingletonSDM: the base and the constructors; the size, 0x1)
template <class TSDMInstance, template <class> class TSDMOp>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<TSDMInstance, TSDMOp<TSDMInstance> > >
{
    BSTSingletonSDM();
    BSTSingletonSDM(const BSTSingletonSDM<TSDMInstance, TSDMOp>&);
    ~BSTSingletonSDM();
};

// src: PDB 1.10.155 (class AnimationClipDataSingleton: the bases, the constructors, the copy assignment, the destructor,
// the virtual functions and the members at their offsets; the size, 0xb0)
class AnimationClipDataSingleton : public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent>,
    public BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    AnimationClipDataSingleton(const AnimationClipDataSingleton& arCopy);
    AnimationClipDataSingleton();
    AnimationClipDataSingleton& operator=(const AnimationClipDataSingleton& arCopy);

    virtual ~AnimationClipDataSingleton();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent& arEventC, BSTEventSource<AnimationDataSetupEvent>* apSource);
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent& arEventC, BSTEventSource<AnimationDataCleanupEvent>* apSource);

protected:
    void RemoveSubgraphAndOffsetData(const SubgraphIdentifier& arIdentifierC);

public:
    BSTHashMap<BSFixedString, LoadedGraphData const*, BSTDefaultScatterTable> mClipGeneratorData;          // 18
    BSTHashMap<BSFixedString, BoundAnimationData*, BSTDefaultScatterTable> mAnimationOffsetData;           // 48
    BSTHashMap<SubgraphIdentifier, SubgraphClipData*, BSTDefaultScatterTable> mSubgraphData;               // 78
    BSReadWriteLock ClipDataSingletonLock;                                                                 // a8
};

// src: PC_PDB_2019 0x14160eef0
void AnimationClipDataSingleton::RemoveSubgraphAndOffsetData(const SubgraphIdentifier& arIdentifierC)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(ClipDataSingletonLock);
    SubgraphClipData* pClipData = 0;
    if (mSubgraphData.GetAt(arIdentifierC, pClipData) && pClipData)
    {
        mSubgraphData.SetAt(arIdentifierC, 0);
        delete pClipData;
    }
}
}   // namespace f4m_14160eef0

// @f4 0x14160f050
// AnimationClipDataSingleton::AddSubgraphDataHelper   animationclipdatasingleton.cpp:572
namespace f4m_14160f060 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14160f060 (function name, parameters and the local)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by their offset)

struct AnimationDataCleanupEvent;
struct AnimationDataSetupEvent;
enum BSEventNotifyControl;
template <class TSourceEvent> class BSTEventSource;

namespace BSStringPool
{
    class Entry;
}

class AnimationClipDataSingleton;
class BoundAnimationData;
class LoadedGraphData;
struct SubgraphClipData;

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int auiCRC;
        GenerateCRC(auiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), auiInitialValue);
        return auiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue)
    {
        return CRC(aData, auiInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct SubgraphIdentifier: the constructors, the copy assignment, the comparison and the member)
struct SubgraphIdentifier
{
    SubgraphIdentifier(const unsigned __int64 aulIdentifier);
    SubgraphIdentifier();
    SubgraphIdentifier& operator=(const SubgraphIdentifier& arIdentifier);
    bool operator==(const SubgraphIdentifier& arIdentifier) const { return ulIdentifier == arIdentifier.ulIdentifier; }

    unsigned __int64 ulIdentifier;    // 00
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
    unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the nested functors, HashToEntry and GetAt;
// SetAt is declared only, where the game's copy is)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct AlwaysMatchFunctor
    {
    };

    struct NoOpPreviousValueFunctor
    {
    };

    static void NoOpFunctor(const KeyType&, const ValueType&);

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }
    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHashValue)
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, auiHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
        TPrevFunc& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, GetAtImpl and the table; Rehash is declared only,
// where the game's copy is)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    ~BSTScatterTableBase() { ClearImpl(true); }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor aPreviousValueHandler;
        bool bInserted = this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler);
        while (!bInserted)
        {
            this->Rehash();
            bInserted = this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler);
        }
        return bInserted;
    }

    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

    EntryType* pTable;

private:
    template <class TFunctor>
    void KillTable(TFunctor& aKillFunctor, bool abFreeMemory);

    void Rehash();
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
    template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage,
    THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const
    {
        return this->GetAtImpl(aKey, aValue);
    }

    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue)
    {
        return this->SetAtImpl(aKey, aValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: the member, the constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer: the constructors, the destructor, the assignments and the
// dereference; the count is the pointed-to object's own reference count)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther)
    {
        pPtr = arspOther.pPtr;
        if (arspOther.pPtr)
            arspOther.pPtr->IncRef();
    }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (class BoundAnimationData: the base, the destructor, operator delete with its parameter and the
// members; the size, 0x38)
class BoundAnimationData : public BSIntrusiveRefCounted
{
public:
    ~BoundAnimationData();

    static void operator delete(void* apMem)
    {
        if (apMem)
            MemoryManager::Instance().Deallocate(apMem, false);
    }

    uint8_t unknown008[0x10];
    uint8_t unknown018[0x10];
    BSFixedString AnimationFilepath;    // 28
    float Duration;                     // 30
    unsigned char EventCount;           // 34
    bool bBindingsAddedToSingleton;     // 35
    uint8_t unknown036[0x2];
};

// src: PDB 1.10.155 (class template BSTArray: the bases, the constructor, the destructor and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class BSReadWriteLock: LockForWrite, UnlockWrite and the other lock operations, the members; the size, 0x8)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;    // 00
    unsigned int uiLock;            // 04
};

// src: PDB 1.10.155 (struct SubgraphClipData: the constructors, the copy assignment, the members and the size, 0x58)
struct SubgraphClipData
{
    SubgraphClipData(const SubgraphClipData& arCopy);
    SubgraphClipData(const BSFixedString& arRootBehaviorC,
                     BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& rmAnimationToAnimationFilepath,
                     BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& aspBoundAnimHolder,
                     const bool abShouldBePermanent, const bool abBindingsAddedToSingletonC);
    SubgraphClipData& operator=(const SubgraphClipData& arCopy);

    BSFixedString RootBehaviorName;                                                         // 00
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> mAnimationToAnimationFilepath;    // 08
    BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> spBoundAnimHolderA;    // 38
    bool bPermanent;                                                                        // 50
    bool bBindingsAddedToSingleton;                                                         // 51
};

// src: PDB 1.10.155 (struct template BSAutoLockWriteLockPolicy: Lock and Unlock)
template <class TLockObj>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(TLockObj& aLock) { aLock.LockForWrite(); }
    static void Unlock(TLockObj& aLock) { aLock.UnlockWrite(); }
};

// src: PDB 1.10.155 (struct template BSAutoLockReadLockPolicy: Lock and Unlock)
template <class TLockObj>
struct BSAutoLockReadLockPolicy
{
    static void Lock(TLockObj& aLock) { aLock.LockForRead(); }
    static void Unlock(TLockObj& aLock) { aLock.UnlockRead(); }
};

// src: PDB 1.10.155 (struct _FILETIME, dwLowDateTime and dwHighDateTime at their offsets; the size, 0x8)
struct _FILETIME
{
    unsigned long dwLowDateTime;    // 00
    unsigned long dwHighDateTime;   // 04
};

// src: PDB 1.10.155 (struct template BSTSDMTraits; the size, 0x1)
template <class TSDMInstance, class TSDMOp>
struct BSTSDMTraits
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer: the constructors, the copy assignment, the destructor; the size, 0x1)
template <class TSDMInstance>
struct BSTSingletonSDMOpStaticBuffer
{
    BSTSingletonSDMOpStaticBuffer(const BSTSingletonSDMOpStaticBuffer<TSDMInstance>&);
    BSTSingletonSDMOpStaticBuffer();
    ~BSTSingletonSDMOpStaticBuffer();
    const BSTSingletonSDMOpStaticBuffer<TSDMInstance>& operator=(const BSTSingletonSDMOpStaticBuffer<TSDMInstance>&);
};

// src: PDB 1.10.155 (class template BSTSingletonSDMBase: the bases, the constructors, the copy assignment and the destructor; the size, 0x1)
template <class TSDMInstance>
struct BSTSingletonSDMBase : public TSDMInstance, private BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>
{
    BSTSingletonSDMBase(const BSTSingletonSDMBase<TSDMInstance>&);
    BSTSingletonSDMBase();
    ~BSTSingletonSDMBase();
    const BSTSingletonSDMBase<TSDMInstance>& operator=(const BSTSingletonSDMBase<TSDMInstance>&);
};

// src: PDB 1.10.155 (class template BSTSingletonSDM: the base and the constructors; the size, 0x1)
template <class TSDMInstance, template <class> class TSDMOp>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<TSDMInstance, TSDMOp<TSDMInstance> > >
{
    BSTSingletonSDM();
    BSTSingletonSDM(const BSTSingletonSDM<TSDMInstance, TSDMOp>&);
    ~BSTSingletonSDM();
};

// src: PDB 1.10.155 (class AnimationClipDataSingleton: the bases, the constructors, the copy assignment, the destructor,
// the virtual functions and the members at their offsets; the size, 0xb0)
class AnimationClipDataSingleton : public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent>,
    public BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    AnimationClipDataSingleton(const AnimationClipDataSingleton& arCopy);
    AnimationClipDataSingleton();
    AnimationClipDataSingleton& operator=(const AnimationClipDataSingleton& arCopy);

    virtual ~AnimationClipDataSingleton();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent& arEventC, BSTEventSource<AnimationDataSetupEvent>* apSource);
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent& arEventC, BSTEventSource<AnimationDataCleanupEvent>* apSource);

protected:
    void RemoveSubgraphAndOffsetData(const SubgraphIdentifier& arIdentifierC);

private:
    void AddSubgraphDataHelper(const SubgraphIdentifier& arIdentifierC, const BSFixedString& arRootGraphNameC,
                               BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& arOutputSubgraphFileToFilepath,
                               BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arBoundAnimationA,
                               const _FILETIME& arSavedTimeC, const bool abShouldBePermanentC,
                               const bool abShouldBoundAnimationsLinkC);

public:
    BSTHashMap<BSFixedString, LoadedGraphData const*, BSTDefaultScatterTable> mClipGeneratorData;          // 18
    BSTHashMap<BSFixedString, BoundAnimationData*, BSTDefaultScatterTable> mAnimationOffsetData;           // 48
    BSTHashMap<SubgraphIdentifier, SubgraphClipData*, BSTDefaultScatterTable> mSubgraphData;               // 78
    BSReadWriteLock ClipDataSingletonLock;                                                                 // a8
};

// src: PC_PDB_2019 0x14160f060
void AnimationClipDataSingleton::AddSubgraphDataHelper(const SubgraphIdentifier& arIdentifierC,
                                                       const BSFixedString& arRootGraphNameC,
                                                       BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& arOutputSubgraphFileToFilepath,
                                                       BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arBoundAnimationA,
                                                       const _FILETIME& arSavedTimeC, const bool abShouldBePermanentC,
                                                       const bool abShouldBoundAnimationsLinkC)
{
    bool bShouldAdd = true;
    SubgraphClipData* pdataToAdd;
    SubgraphClipData* pexistingData = 0;    // Q14: the existing entry's value across the read lock, kept for the bytes (the PDB lists no such local; the first lookup written into pdataToAdd makes the target DIFFER)
    bool bFound;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(ClipDataSingletonLock);
        bFound = mSubgraphData.GetAt(arIdentifierC, pexistingData);
    }
    if (bFound)
    {
        if (abShouldBePermanentC)
        {
            if (pexistingData)
                delete pexistingData;
        }
        else if (pexistingData)
        {
            bShouldAdd = false;
        }
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(ClipDataSingletonLock);
        if (!mSubgraphData.GetAt(arIdentifierC, pexistingData))
        {
            pdataToAdd = 0;
            mSubgraphData.SetAt(arIdentifierC, pdataToAdd);
        }
    }
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(ClipDataSingletonLock);
        if (bShouldAdd)
        {
            pdataToAdd = new SubgraphClipData(arRootGraphNameC, arOutputSubgraphFileToFilepath, arBoundAnimationA,
                                              abShouldBePermanentC, abShouldBoundAnimationsLinkC);
            mSubgraphData.SetAt(arIdentifierC, pdataToAdd);
        }
    }
}
}   // namespace f4m_14160f060

// @f4 0x14160f360
// AnimationClipDataSingleton::ReadSubgraphDataHelper   animationclipdatasingleton.cpp:614
namespace f4m_14160f370 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// Q14: the engine's global deallocation over its memory manager
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}

// src: PC_PDB_2019 (class, four floats)
class NiQuaternion
{
public:
    float w;
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (the absolute position after the vtable)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int aiNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual void SetEndianSwap(bool abDoSwap) = 0;
    virtual unsigned __int64 DoRead(void* apvBuffer, unsigned __int64 auiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* apvBuffer, unsigned __int64 auiBytes) = 0;

    unsigned __int64 Read(void* apvBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiRead = DoRead(apvBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

// src: PC_PDB_2019 (class, the base and the members, 0x30)
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    unsigned int GetLine(char* apBuffer, unsigned int auiMaxBytes, int aiDelimiter);

    void* spStream;
    void* pBuffer;
    unsigned __int64 uiStreamPos;
    int eLastError;
};

// SaveLoadBinaryHelpers::LoadString
void SaveLoadBinaryHelpers_LoadFixedString(BSResourceNiBinaryStream& arStream, BSFixedString& arString);

struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

struct _FILETIME
{
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(unsigned int auiInitialCount) { InitialReserve(auiInitialCount); }
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    bool InitialReserve(unsigned int auiCount)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), auiCount, sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized(static_cast<IAllocatorFunctor&>(BSTArrayAllocatorFunctor<TAllocator>(this)), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->data);
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

namespace TupleUtils
{
    template <class T0, class T1>
    struct FirstObjectSortingFunctor
    {
    };
}

template <class T, class TFunctor, class TAllocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, TAllocator>& arA, const TFunctor& arFunctor, unsigned int auiLow, unsigned int auiHigh);
template <class T, class TFunctor, class TAllocator>
void ArrayQuickSortRecursive(BSTArray<T, TAllocator>& arA, const TFunctor& arFunctor, unsigned int auiLow, unsigned int auiHigh);

// Q14: the sort's first level, inlined over the array
template <class T, class TFunctor, class TAllocator>
inline void ArrayQuickSort(BSTArray<T, TAllocator>& arA, const TFunctor& arFunctor)
{
    unsigned int uiCount = arA.size;
    if (uiCount > 1)
    {
        unsigned int uiHigh = uiCount - 1;
        if (uiHigh != 0)
        {
            unsigned int uiPivot = ArrayPartitionRecursive(arA, arFunctor, 0, uiHigh);
            if (uiPivot != 0)
                ArrayQuickSortRecursive(arA, arFunctor, 0, uiPivot - 1);
            if (uiPivot < arA.size - 1)
                ArrayQuickSortRecursive(arA, arFunctor, uiPivot + 1, uiHigh);
        }
    }
}

// src: PC_PDB_2019 (the reference count first)
class BoundAnimationData
{
public:
    ~BoundAnimationData();

    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }
    template <class T>
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        pPtr = pNew;
        if (pNew)
            RefManager::Acquire(pNew);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld)
            RefManager::Release(pOld);
    }

    T* pPtr;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const K& arKey, const V& arValue) : key(arKey), value(arValue) {}

    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class E>
struct BSTScatterTableHeapAllocator
{
};

template <class K, class V, class S, class H, class A, int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

extern char DAT_143789d28;   // the scatter tables' end-of-chain sentinel

template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);

    unsigned __int64 unk00;
};

// Q14: the scatter table's fields and its inline insert, as the engine's template code reads
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::value_type V;
    typedef typename Traits::entry_type Entry;

    BSTScatterTableBase() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(reinterpret_cast<Entry*>(&DAT_143789d28)), pEntries(0) {}
    // Q14: inlined into the owner's scope in the game
    __forceinline ~BSTScatterTableBase()
    {
        if (pEntries)
        {
            Entry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                    pEntry->~Entry();
                }
                ++pEntry;
            }
            MemoryManager::Instance().Deallocate(pEntries, false);
        }
    }

    void Reserve(unsigned int auiCount) { ReserveImpl(auiCount); }

    static unsigned int Hash(const K& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }

    Entry* GetFreeEntry()
    {
        Entry* pFree = 0;
        if (uiFree)
        {
            do
            {
                uiLastFree = (uiLastFree - 1) & (uiCapacity - 1);
                Entry* pEntry = &pEntries[uiLastFree];
                if (!pEntry->pNext)
                    pFree = pEntry;
            } while (!pFree);
            --uiFree;
        }
        return pFree;
    }

    // Q14: inlined into the insert in the game
    __forceinline bool SetAt(Entry* apEntries, unsigned int auiHash, const K& arKey, const V& arValue)
    {
        if (!apEntries)
            return false;
        Entry* pIdeal = &apEntries[auiHash & (uiCapacity - 1)];
        if (!pIdeal->pNext)
        {
            new (pIdeal) Entry(arKey, arValue);
            --uiFree;
            pIdeal->pNext = pSentinel;
            return true;
        }
        Entry* pEntry = pIdeal;
        do
        {
            if (pEntry->key.pData == arKey.pData)
            {
                pEntry->value = arValue;
                return true;
            }
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
        Entry* pFree = GetFreeEntry();
        if (!pFree)
            return false;
        Entry* pHome = &apEntries[Hash(pIdeal->key) & (uiCapacity - 1)];
        if (pIdeal == pHome)
        {
            Entry* pNext = pIdeal->pNext;
            new (pFree) Entry(arKey, arValue);
            pFree->pNext = pNext;
            pIdeal->pNext = pFree;
        }
        else
        {
            Entry* pPrev = pHome;
            while (pPrev->pNext != pIdeal)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(Entry), pIdeal, sizeof(Entry));
            pPrev->pNext = pFree;
            new (pIdeal) Entry(arKey, arValue);
            pIdeal->pNext = pSentinel;
        }
        return true;
    }

    // Q14: the insert is inlined into the caller in the game
    __forceinline void Insert(const K& arKey, const V& arValue)
    {
        const unsigned int uiHash = Hash(arKey);
        while (!SetAt(pEntries, uiHash, arKey, arValue))
            Rehash();
    }

protected:
    void ReserveImpl(unsigned int auiCount);

private:
    void Rehash();
    bool MoveEntry(Entry* apEntries, unsigned int auiHash, Entry* apEntry);
    Entry* GetNewEntry(Entry* apIdeal);

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    unsigned __int64 uiAllocatorPad;
    Entry* pEntries;
};

// Q14: same-unit bodies of the table's out-of-line members (they change only the table they are called on)
template <class Traits>
void BSTScatterTableBase<Traits>::ReserveImpl(unsigned int auiCount)
{
    if (auiCount && !pEntries && !uiCapacity)
    {
        unsigned int uiNewCapacity = 1;
        for (unsigned int uiBits = 31; uiNewCapacity < auiCount && uiBits--;)
            uiNewCapacity += uiNewCapacity;
        pEntries = static_cast<Entry*>(MemoryManager::Instance().Allocate(uiNewCapacity * sizeof(Entry), 0, false));
        if (pEntries)
        {
            uiCapacity = uiNewCapacity;
            uiFree = uiNewCapacity;
            uiLastFree = uiNewCapacity;
            Entry* pEntry = pEntries;
            for (unsigned int uiCount = uiNewCapacity; uiCount; --uiCount, ++pEntry)
                pEntry->pNext = 0;
        }
    }
}

template <class Traits>
typename BSTScatterTableBase<Traits>::Entry* BSTScatterTableBase<Traits>::GetNewEntry(Entry*)
{
    return GetFreeEntry();
}

template <class Traits>
bool BSTScatterTableBase<Traits>::MoveEntry(Entry* apEntries, unsigned int auiHash, Entry* apEntry)
{
    if (!apEntries)
        return false;
    Entry* pIdeal = &apEntries[auiHash & (uiCapacity - 1)];
    if (!pIdeal->pNext)
    {
        memcpy_s(pIdeal, sizeof(Entry), apEntry, sizeof(Entry));
        pIdeal->pNext = pSentinel;
        --uiFree;
        return true;
    }
    Entry* pFree = GetNewEntry(pIdeal);
    Entry* pHome = &apEntries[Hash(pIdeal->key) & (uiCapacity - 1)];
    if (pHome == pIdeal)
    {
        memcpy_s(pFree, sizeof(Entry), apEntry, sizeof(Entry));
        pFree->pNext = pIdeal->pNext;
        pIdeal->pNext = pFree;
    }
    else
    {
        Entry* pPrev = pHome;
        while (pPrev->pNext != pIdeal)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(Entry), pIdeal, sizeof(Entry));
        pPrev->pNext = pFree;
        memcpy_s(pIdeal, sizeof(Entry), apEntry, sizeof(Entry));
        pIdeal->pNext = pSentinel;
    }
    return true;
}

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    const unsigned int uiOldCapacity = uiCapacity;
    Entry* const pOldEntries = pEntries;
    const unsigned int uiNewCapacity = uiOldCapacity ? uiOldCapacity * 2 : 8;
    Entry* pNewEntries = static_cast<Entry*>(MemoryManager::Instance().Allocate(uiNewCapacity * sizeof(Entry), 0, false));
    uiCapacity = uiNewCapacity;
    uiFree = uiNewCapacity;
    pEntries = pNewEntries;
    uiLastFree = uiNewCapacity;
    if (pNewEntries)
    {
        Entry* pEntry = pNewEntries;
        for (unsigned int uiCount = uiNewCapacity; uiCount; --uiCount, ++pEntry)
            pEntry->pNext = 0;
    }
    if (pOldEntries)
    {
        Entry* pEntry = pOldEntries;
        for (unsigned int uiCount = uiOldCapacity; uiCount--; ++pEntry)
        {
            if (pEntry->pNext)
                MoveEntry(pEntries, Hash(pEntry->key), pEntry);
        }
        MemoryManager::Instance().Deallocate(pOldEntries, false);
    }
}

struct BSTDefaultScatterTable;

template <class K, class V, class Table>
class BSTHashMap : public BSTScatterTableKernel<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >,
                   public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

// Q14: the table's members are compiled ahead of the reader, as in the game's unit
template class BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage> >, 8> >;

namespace
{
    // src: PC_PDB_2019 (struct, 0x70: the clip name, its offset and the three keyed tracks)
    struct AnimBoundDataTemp
    {
        ~AnimBoundDataTemp();

        BSFixedString animationName;
        float fOffset;
        BSScrapArray<BSTTuple<float, NiPoint3> > positionsA;
        BSScrapArray<BSTTuple<float, NiQuaternion> > rotationsA;
        BSScrapArray<BSTTuple<float, BSFixedString> > annotationsA;
    };

    void ReadBoundAnimDataBinary(unsigned int auiVersion, BSResourceNiBinaryStream& arFileToReadFrom, BSScrapArray<AnimBoundDataTemp>& arDataA);
    void ReadBoundAnimDataPlainText(unsigned int auiVersion, BSResourceNiBinaryStream& arFileToReadFrom, BSScrapArray<AnimBoundDataTemp>& arDataA);
}

struct SubgraphClipData;

class AnimationClipDataSingleton
{
private:
    bool ReadSubgraphDataHelper(BSResourceNiBinaryStream& arFileToReadFrom, SubgraphIdentifier const& arIdentifierC, _FILETIME const& arSavedTimeC,
                                bool abShouldStoreC, bool abAlwaysInMemoryC, bool abShouldBoundAnimationsLinkC);
    bool AddBoundAnimationDataHelper(const BSFixedString& arAnimationName, float afOffset, const BSScrapArray<BSTTuple<float, NiPoint3> >& arPositionsA,
                                     const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationsA,
                                     const BSScrapArray<BSTTuple<float, BSFixedString> >& arAnnotationsA, bool abAlwaysInMemory, bool abAddRef,
                                     bool abShouldBoundAnimationsLink, BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>& arspData);
    void AddSubgraphDataHelper(const SubgraphIdentifier& arIdentifierC, const BSFixedString& arAnimationFilepath,
                               BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& arSubgraphAnimationMapping,
                               BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arBoundAnimationDataA,
                               const _FILETIME& arSavedTimeC, bool abAlwaysInMemoryC, bool abShouldBoundAnimationsLinkC);
    bool StoreSubgraphData(const SubgraphIdentifier& arIdentifierC, SubgraphClipData* apData);
    SubgraphClipData* FindSubgraphData(const SubgraphIdentifier& arIdentifierC)
    {
        SubgraphClipData* pFound = 0;
        SubgraphEntry* pEntry = pSubgraphEntries;
        if (pEntry)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, arIdentifierC.ulIdentifier, 0);
            pEntry += uiHash & (uiSubgraphCapacity - 1);
            if (pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.ulIdentifier == arIdentifierC.ulIdentifier)
                    {
                        pFound = pEntry->value;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != pSubgraphSentinel);
            }
        }
        return pFound;
    }
    void ReleaseSubgraphData(SubgraphClipData* apData);
    void GrowSubgraphData();
    void LinkSubgraphData(const SubgraphIdentifier& arIdentifierC);
    bool StoreBoundAnimationData(const BSFixedString& arAnimationName, BoundAnimationData* apData);
    void GrowBoundAnimationData();
    void LinkBoundAnimationData(BoundAnimationData* apData, BoundAnimationData* apOther);
    BoundAnimationData* FindBoundAnimationData(const BSFixedString& arAnimationName)
    {
        BoundAnimationData* pFound = 0;
        OffsetEntry* pEntry = pOffsetEntries;
        if (pEntry)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arAnimationName.pData), 0);
            pEntry += uiHash & (uiOffsetCapacity - 1);
            if (pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == arAnimationName.pData)
                    {
                        pFound = pEntry->value;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != pOffsetSentinel);
            }
        }
        return pFound;
    }

public:
    void* pSinkVtable00;
    void* pSinkVtable08;
    unsigned __int64 uiSingletonPad10;
    unsigned __int64 uiClipGeneratorData18, uiClipGeneratorData20, uiClipGeneratorData28, uiClipGeneratorData30, uiClipGeneratorData38, uiClipGeneratorData40;
    struct OffsetEntry
    {
        BSFixedString key;
        BoundAnimationData* value;
        OffsetEntry* pNext;
    };
    unsigned int uiOffsetPad48, uiOffsetPad4C;
    unsigned int uiOffsetCapacity, uiOffsetFree;
    unsigned int uiOffsetLastFree, uiOffsetPad5C;
    OffsetEntry* pOffsetSentinel;
    unsigned __int64 uiOffsetAllocatorPad;
    OffsetEntry* pOffsetEntries;
    struct SubgraphEntry
    {
        SubgraphIdentifier key;
        SubgraphClipData* value;
        SubgraphEntry* pNext;
    };
    unsigned int uiSubgraphPad78, uiSubgraphPad7C;
    unsigned int uiSubgraphCapacity, uiSubgraphFree;
    unsigned int uiSubgraphLastFree, uiSubgraphPad8C;
    SubgraphEntry* pSubgraphSentinel;
    unsigned __int64 uiSubgraphAllocatorPad;
    SubgraphEntry* pSubgraphEntries;
    BSReadWriteLock ClipDataSingletonLock;
};
// Q14: the clip data of one subgraph takes over the mapping table and the bound animation array it is built from
struct SubgraphClipData
{
    SubgraphClipData(const BSFixedString& arAnimationFilepath, BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& arMapping,
                     BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arBoundA,
                     const _FILETIME& arSavedTimeC, bool abAlwaysInMemory, bool abLink);

    BSFixedString AnimationFilepath;
    BSFixedString* pMappingEntries;
    unsigned int uiMappingCapacity;
    unsigned int uiMappingFree;
    void* pBoundData;
    unsigned int uiBoundCapacity;
    unsigned int uiBoundSize;
    _FILETIME SavedTime;
    bool bAlwaysInMemory;
    bool bLink;
};

SubgraphClipData::SubgraphClipData(const BSFixedString& arAnimationFilepath, BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& arMapping,
                                   BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arBoundA,
                                   const _FILETIME& arSavedTimeC, bool abAlwaysInMemory, bool abLink)
    : AnimationFilepath(arAnimationFilepath)
{
    pMappingEntries = reinterpret_cast<BSFixedString*>(arMapping.pEntries);
    uiMappingCapacity = arMapping.uiCapacity;
    uiMappingFree = arMapping.uiFree;
    arMapping.pEntries = 0;
    arMapping.uiCapacity = 0;
    arMapping.uiFree = 0;
    arMapping.uiLastFree = 0;
    pBoundData = arBoundA.data;
    uiBoundCapacity = arBoundA.capacity;
    uiBoundSize = arBoundA.size;
    arBoundA.data = 0;
    arBoundA.capacity = 0;
    arBoundA.size = 0;
    SavedTime = arSavedTimeC;
    bAlwaysInMemory = abAlwaysInMemory;
    bLink = abLink;
}

extern BSReadWriteLock DAT_ClipDataSingletonLock;

// Q14: same-unit body of the helper ahead of the reader: it hands the table and the array to new clip data and stores it
void AnimationClipDataSingleton::AddSubgraphDataHelper(const SubgraphIdentifier& arIdentifierC, const BSFixedString& arAnimationFilepath,
                                                       BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& arSubgraphAnimationMapping,
                                                       BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>& arBoundAnimationDataA,
                                                       const _FILETIME& arSavedTimeC, bool abAlwaysInMemoryC, bool abShouldBoundAnimationsLinkC)
{
    ClipDataSingletonLock.LockForRead();
    SubgraphClipData* pExisting = FindSubgraphData(arIdentifierC);
    ClipDataSingletonLock.UnlockRead();
    if (pExisting)
        ReleaseSubgraphData(pExisting);
    void* pMemory = MemoryManager::Instance().Allocate(sizeof(SubgraphClipData), 0, false);
    SubgraphClipData* pData = pMemory ? new (pMemory) SubgraphClipData(arAnimationFilepath, arSubgraphAnimationMapping, arBoundAnimationDataA, arSavedTimeC,
                                                                       abAlwaysInMemoryC, abShouldBoundAnimationsLinkC) : 0;
    ClipDataSingletonLock.LockForWrite();
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arIdentifierC.ulIdentifier, 0);
        while (!StoreSubgraphData(arIdentifierC, pData))
            GrowSubgraphData();
        if (abAlwaysInMemoryC)
        {
            BSCRC32::GenerateCRC(uiHash, arIdentifierC.ulIdentifier, uiHash);
            while (!StoreSubgraphData(arIdentifierC, pData))
                GrowSubgraphData();
        }
    }
    ClipDataSingletonLock.UnlockWrite();
    if (pExisting)
    {
        ClipDataSingletonLock.LockForWrite();
        while (!StoreSubgraphData(arIdentifierC, pExisting))
            GrowSubgraphData();
        ClipDataSingletonLock.UnlockWrite();
    }
    if (abShouldBoundAnimationsLinkC)
    {
        ClipDataSingletonLock.LockForRead();
        if (FindSubgraphData(arIdentifierC) == pData)
            LinkSubgraphData(arIdentifierC);
        ClipDataSingletonLock.UnlockRead();
    }
}

BoundAnimationData* FUN_141610000(const BSFixedString& arAnimationName, float afOffset, const BSScrapArray<BSTTuple<float, NiPoint3> >& arPositionsA,
                                  const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationsA,
                                  const BSScrapArray<BSTTuple<float, BSFixedString> >& arAnnotationsA, bool abLink);   // stand-in: BoundAnimationData factory

// Q14: same-unit body of the helper ahead of the reader: it finds or builds the bound data and hands it back through the smart pointer
bool AnimationClipDataSingleton::AddBoundAnimationDataHelper(const BSFixedString& arAnimationName, float afOffset, const BSScrapArray<BSTTuple<float, NiPoint3> >& arPositionsA,
                                                             const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationsA,
                                                             const BSScrapArray<BSTTuple<float, BSFixedString> >& arAnnotationsA, bool abAlwaysInMemory, bool abAddRef,
                                                             bool abShouldBoundAnimationsLink, BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>& arspData)
{
    ClipDataSingletonLock.LockForRead();
    BoundAnimationData* pData = FindBoundAnimationData(arAnimationName);
    ClipDataSingletonLock.UnlockRead();
    bool bCreated = false;
    if (!pData)
    {
        pData = FUN_141610000(arAnimationName, afOffset, arPositionsA, arRotationsA, arAnnotationsA, abShouldBoundAnimationsLink);
        if (!pData)
            return false;
        ClipDataSingletonLock.LockForWrite();
        BoundAnimationData* pExisting = FindBoundAnimationData(arAnimationName);
        if (pExisting)
        {
            BSTSmartPointerIntrusiveRefCount::Release(pData);
            pData = pExisting;
        }
        else
        {
            while (!StoreBoundAnimationData(arAnimationName, pData))
                GrowBoundAnimationData();
            if (abAlwaysInMemory)
            {
                while (!StoreBoundAnimationData(arAnimationName, pData))
                    GrowBoundAnimationData();
            }
            bCreated = true;
        }
        ClipDataSingletonLock.UnlockWrite();
    }
    for (unsigned int i = 0; i < arAnnotationsA.size; ++i)
    {
        const BSTTuple<float, BSFixedString>& rKey = static_cast<const BSTTuple<float, BSFixedString>*>(arAnnotationsA.data)[i];
        if (rKey.first > afOffset)
        {
            ClipDataSingletonLock.LockForRead();
            BoundAnimationData* pOther = FindBoundAnimationData(rKey.second);
            ClipDataSingletonLock.UnlockRead();
            if (pOther && pOther != pData)
                LinkBoundAnimationData(pData, pOther);
        }
    }
    if (abAddRef)
        BSTSmartPointerIntrusiveRefCount::Acquire(pData);
    BoundAnimationData* pOld = arspData.pPtr;
    arspData.pPtr = pData;
    if (pOld)
        BSTSmartPointerIntrusiveRefCount::Release(pOld);
    return bCreated || abAddRef;
}

// src: PC_PDB_2019 0x14160f370
bool AnimationClipDataSingleton::ReadSubgraphDataHelper(BSResourceNiBinaryStream& arFileToReadFrom, SubgraphIdentifier const& arIdentifierC,
                                                        _FILETIME const& arSavedTimeC, bool abShouldStoreC, bool abAlwaysInMemoryC,
                                                        bool abShouldBoundAnimationsLinkC)
{
    char line[1024];
    arFileToReadFrom.GetLine(line, 1024, '\n');
    BSStringUtilities::Rstrip(line);
    const unsigned int uiVersion = atoi(&line[1]);

    BSFixedString animationFilepath;
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> subgraphAnimationMapping;
    if (uiVersion >= 4)
    {
        SaveLoadBinaryHelpers_LoadFixedString(arFileToReadFrom, animationFilepath);
        unsigned int numSubgraphDataMapping = 0;
        arFileToReadFrom.Read(&numSubgraphDataMapping, sizeof(numSubgraphDataMapping));
        subgraphAnimationMapping.Reserve(numSubgraphDataMapping);
        for (unsigned int i = 0; i < numSubgraphDataMapping; ++i)
        {
            BSFixedString animationName;
            BSFixedString subgraphName;
            SaveLoadBinaryHelpers_LoadFixedString(arFileToReadFrom, animationName);
            SaveLoadBinaryHelpers_LoadFixedString(arFileToReadFrom, subgraphName);
            subgraphAnimationMapping.Insert(animationName, subgraphName);
        }
    }

    BSScrapArray<AnimBoundDataTemp> readData;
    // The store flag has no observable effect here. Copying it releases its
    // parameter slot for reuse by the mapping loop and annotation sorter.
    const bool shouldStore = abShouldStoreC;
    bool bResult = false;
    if (arFileToReadFrom)
    {
        if (uiVersion >= 3)
            ReadBoundAnimDataBinary(uiVersion, arFileToReadFrom, readData);
        else
            ReadBoundAnimDataPlainText(uiVersion, arFileToReadFrom, readData);

        if (uiVersion <= 3)
        {
            for (AnimBoundDataTemp& rData : readData)
            {
                TupleUtils::FirstObjectSortingFunctor<float, BSFixedString> sorter;
                ArrayQuickSort(rData.annotationsA, sorter);
            }
        }

        bResult = true;
        BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> boundAnimationDataA(readData.size);
        BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> spboundAnimationData;
        for (AnimBoundDataTemp& rData : readData)
        {
            if (AddBoundAnimationDataHelper(rData.animationName, rData.fOffset, rData.positionsA, rData.rotationsA, rData.annotationsA, false, true,
                                            abShouldBoundAnimationsLinkC, spboundAnimationData))
                boundAnimationDataA.Add(spboundAnimationData);
        }
        AddSubgraphDataHelper(arIdentifierC, animationFilepath, subgraphAnimationMapping, boundAnimationDataA, arSavedTimeC, abAlwaysInMemoryC,
                              abShouldBoundAnimationsLinkC);
    }
    return bResult;
}
}   // namespace f4m_14160f370

// @f4 0x14160fa40
// AnimationClipDataSingleton::AddBoundAnimationDataHelper   animationclipdatasingleton.cpp:672
namespace f4m_14160fa50 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apFence);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& auiCRC, uint64_t auiData, uint32_t auiSeed);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSReadLocker {
public:
    explicit BSReadLocker(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSReadLocker()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSWriteLocker {
public:
    explicit BSWriteLocker(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSWriteLocker()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

class NiQuaternion {
public:
    float w;
    float x;
    float y;
    float z;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BoundAnimationData {
public:
    ~BoundAnimationData();

    static BoundAnimationData* Create(const BSFixedString& arAnimationPath, float aDuration,
                                      const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationData,
                                      const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationData,
                                      const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventA, bool abCreatedAtRuntime);

    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static __forceinline void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            delete pPtr;
    }

    const BSTSmartPointer& operator=(T* apObject);
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pPtr;
        if (arRhs.pPtr != pOld) {
            if (arRhs.pPtr)
                RefManager::Acquire(arRhs.pPtr);
            pPtr = arRhs.pPtr;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    __forceinline Entry* Find(const Key& arKey) const
    {
        uint32_t uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (uint64_t)arKey.pData, 0);
        if (!pTable)
            return 0;
        Entry* pEntry = &pTable[uiCRC & (uiSize - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        do {
            if (pEntry->key.pData == arKey.pData)
                return pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return 0;

    }

    char pad00[0xc];
    uint32_t uiSize;
    char pad10[0x8];
    Entry* pSentinel;
    char pad20[0x8];
    Entry* pTable;
};

class AnimationClipDataSingleton {
private:
    bool AddBoundAnimationDataHelper(const BSFixedString& arAnimationPathC, float aDuration,
                                     const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationDataC,
                                     const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationDataC,
                                     const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventAC, bool aCreatedAtRuntimeC,
                                     bool aReplaceOldBindingsC, bool abShouldBoundAnimationsLinkC,
                                     BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>& aspStoredBinding);

public:
    char pad00[0x48];
    BSTHashMap<BSFixedString, BoundAnimationData*> mAnimationOffsetData;
    char pad78[0x30];
    BSReadWriteLock ClipDataSingletonLock;
};

// src: PC_PDB_2019
bool AnimationClipDataSingleton::AddBoundAnimationDataHelper(const BSFixedString& arAnimationPathC, float aDuration,
                                                             const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationDataC,
                                                             const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationDataC,
                                                             const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventAC, bool aCreatedAtRuntimeC,
                                                             bool aReplaceOldBindingsC, bool abShouldBoundAnimationsLinkC,
                                                             BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>& aspStoredBinding)
{
    bool bResult = false;
    if (arAnimationPathC.QLength() != 0) {
        BSTSmartPointer<BoundAnimationData> spExisting;
        {
            BSReadLocker kLocker(&ClipDataSingletonLock);
            BSTScatterTableEntry<BSFixedString, BoundAnimationData*>* pEntry = mAnimationOffsetData.Find(arAnimationPathC);
            BoundAnimationData* pData = 0;
            if (pEntry)
                pData = pEntry->value;
            if (pData) {
                pData->IncRef();
                spExisting.pPtr = pData;
            }
    
        }

        if (!spExisting.pPtr) {
            if (abShouldBoundAnimationsLinkC) {
                BSWriteLocker kLocker(&ClipDataSingletonLock);
                aspStoredBinding = BoundAnimationData::Create(arAnimationPathC, aDuration, arTranslationDataC, arRotationDataC, arEventAC, true);
            } else {
                aspStoredBinding = BoundAnimationData::Create(arAnimationPathC, aDuration, arTranslationDataC, arRotationDataC, arEventAC, false);
            }
        } else {
            aspStoredBinding = spExisting;
        }

    bResult = aspStoredBinding.pPtr != 0;
    }
    return bResult;

}
}   // namespace f4m_14160fa50

// @f4 0x1416100e0
// AnimationClipDataSingleton::RemoveAnimationOffsetData   animationclipdatasingleton.cpp:777
namespace f4m_1416100f0 {
// src: PC_PDB_2019 (BoundAnimationData, 0x38 bytes; used here through pointers only)
class BoundAnimationData;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSReadWriteLock::LockForWrite, UnlockWrite)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x00
    unsigned int uiLock;           // 0x04
};

// Holds a write lock for the life of the object.
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

struct ScatterTable1416134a0;
struct ScatterTableEntry1416134a0;

// The conditional remove of this map's table (PC_PDB_2019: BSTScatterTableKernel<...>::ConditionalRemoveAt with the
// AlwaysMatchExtractValueFunctor), under the name the symbol map binds; the functor's first member points at the
// place for the removed value.
bool ScatterTable_Remove_1416134a0(ScatterTable1416134a0* apTable, ScatterTableEntry1416134a0* apEntries, unsigned int auiHash, const BSFixedString* apKey, unsigned __int64** apFunctor);

// One slot of a scatter table; a free slot has no next entry.
template <class TKey, class TValue>
struct BSTScatterTableEntry
{
    TKey Key;                      // 0x00
    TValue Value;                  // 0x08
    BSTScatterTableEntry* pNext;   // 0x10
};

// Hash of a key: the CRC of the string pool entry's address.
template <class TKey>
struct BSTScatterKeyHash
{
    unsigned int operator()(const TKey& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }
};

template <class TKey, class TValue>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<TKey, TValue> entry_type;

    // Hands the removed entry's value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(TValue* apValue) : pValue(apValue) {}

        TValue* pValue;          // 0x00
        void* pUnknown08;        // 0x08: the game keeps 16 bytes for the functor; this half is not written here
    };

    // The entry of a key, or null; chains end at the table's sentinel.
    __forceinline entry_type* find(const TKey& arKey) const
    {
        unsigned int uiHash = BSTScatterKeyHash<TKey>()(arKey);
        entry_type* pTable = pEntries;
        entry_type* pFound = 0;
        if (pTable)
        {
            entry_type* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEnd);
            }
        }
        return pFound;
    }

    // Copies the value of a key into arValue; false when the key is absent.
    __forceinline bool GetAt(const TKey& arKey, TValue& arValue) const
    {
        entry_type* pEntry = find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    // Removes the key and hands back its value; false when it is not there.
    bool GetAndRemove(const TKey& arKey, TValue& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        return ScatterTable_Remove_1416134a0(reinterpret_cast<ScatterTable1416134a0*>(&uiPad08), reinterpret_cast<ScatterTableEntry1416134a0*>(pEntries), uiHash, &arKey, reinterpret_cast<unsigned __int64**>(&kFunctor));
    }

    unsigned __int64 pad00;        // 0x00
    unsigned int uiPad08;          // 0x08
    unsigned int uiSize;           // 0x0c
    unsigned int uiFree;           // 0x10
    unsigned int uiGood;           // 0x14
    const entry_type* pEnd;        // 0x18
    unsigned __int64 pad20;        // 0x20
    entry_type* pEntries;          // 0x28
};

// src: PC_PDB_2019 (AnimationClipDataSingleton, 0xb0 bytes)
class AnimationClipDataSingleton
{
private:
    void RemoveAnimationOffsetData(const BSFixedString& arAnimationFilepathC, const BoundAnimationData* apBoundDataC);

public:
    char unknown_0000[0x18];                                              // the two event sinks and the singleton base
    char mClipGeneratorData[0x30];                                        // 0x18: BSTHashMap<BSFixedString, const LoadedGraphData*>
    BSTHashMap<BSFixedString, BoundAnimationData*> mAnimationOffsetData;  // 0x48
    char mSubgraphData[0x30];                                             // 0x78: BSTHashMap<SubgraphIdentifier, SubgraphClipData*>
    BSReadWriteLock ClipDataSingletonLock;                                // 0xa8
};

// Forgets the offset data registered for an animation file, but only when the registered data is this very object.
// src: PC_PDB_2019 0x1416100f0
void AnimationClipDataSingleton::RemoveAnimationOffsetData(const BSFixedString& arAnimationFilepathC, const BoundAnimationData* apBoundDataC)
{
    BSAutoWriteLock kLocker(ClipDataSingletonLock);
    // Q14: a single pass. The game's frame (the matched data in the last home slot, both parameter home slots left
    // to the saved registers) only comes out when the lookup sits inside a loop; the loop itself leaves no code.
    for (unsigned int uiPass = 0; uiPass < 1; ++uiPass)
    {
        BoundAnimationData* pmatchedBoundData = 0;
        if (mAnimationOffsetData.GetAt(arAnimationFilepathC, pmatchedBoundData) && pmatchedBoundData == apBoundDataC)
            mAnimationOffsetData.GetAndRemove(arAnimationFilepathC, pmatchedBoundData);
    }
}
}   // namespace f4m_1416100f0

// @f4 0x1416101e0
// ClipGeneratorData::Create   animationclipdatasingleton.cpp:794
namespace f4m_1416101f0 {
class MemoryManager {
protected:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);

public:
  static __forceinline MemoryManager *GetSingleton();
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
__forceinline MemoryManager *MemoryManager::GetSingleton() {
  if (DAT_1438cce00 != 2)
    MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return (MemoryManager *)DAT_1438cc980;
}

class BSFixedString {
public:
  BSFixedString();
  BSFixedString(const BSFixedString &aRhs);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &aRhs);
  const char *pData;
};

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
  BSTTuple() {}
  BSTTuple(const T1 &a1, const T2 &a2) : first(a1), second(a2) {}
  BSTTuple &operator=(const BSTTuple &aRhs) {
    if (&aRhs != this) {
      first = aRhs.first;
      second = aRhs.second;
    }
    return *this;
  }
};

template <class K, class V> class BSTScrapHashMap {
public:
  struct Entry {
    BSTTuple<K, V> value;
    Entry *pNext;
  };
  class const_iterator {
  public:
    const_iterator(Entry *apEntry, Entry *apEnd) : pEntry(apEntry), pEnd(apEnd) {}
    const BSTTuple<K, V> *operator->() const { return &pEntry->value; }
    const BSTTuple<K, V> &operator*() const { return pEntry->value; }
    bool operator!=(const const_iterator &aRhs) const { return pEntry != aRhs.pEntry; }
    const_iterator &operator++() {
      do
        ++pEntry;
      while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    Entry *pEntry;
    Entry *pEnd;
  };
  static bool IsEmpty(const Entry *apCur, const Entry *apEnd) { return apCur < apEnd && apCur->pNext == 0; }
  unsigned int size() const { return uiCapacity - uiFree; }
  const_iterator begin() const {
    Entry *pBegin = 0;
    Entry *pLast = 0;
    if (pEntries) {
      pBegin = pEntries;
      pLast = pEntries + uiCapacity;
      while (IsEmpty(pBegin, pLast))
        ++pBegin;
    }
    return const_iterator(pBegin, pLast);
  }
  const_iterator end() const {
    Entry *pLast = pEntries ? pEntries + uiCapacity : 0;
    return const_iterator(pLast, pLast);
  }
  char pad00[0xc];
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  void *pSentinel;
  void *pScrapHeap;
  Entry *pEntries;
};

struct ClipEvent {
  BSFixedString Name;
  float Time;
  bool Flag;
  ClipEvent(const BSFixedString &arName, const BSTTuple<float, bool> &arInfo)
      : Name(arName), Time(arInfo.first), Flag(arInfo.second) {}
};

class ClipGeneratorData {
public:
  BSFixedString BoundAnimationName;
  float Speed;
  float CropStartTime;
  unsigned char EventCount;
  bool Mirrored;
  bool Dynamic;
  ClipEvent *GetEvents() { return reinterpret_cast<ClipEvent *>(this + 1); }
  static ClipGeneratorData *
  Create(const BSFixedString &arBoundAnimationName,
         const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> > &arEvents, float aSpeed,
         float aCropStart, bool aMirrored, bool aDynamic);
};

// src: PC_PDB_2019 0x1416101f0
ClipGeneratorData *ClipGeneratorData::Create(
    const BSFixedString &arBoundAnimationName,
    const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> > &arEvents, float aSpeed,
    float aCropStart, bool aMirrored, bool aDynamic) {
  unsigned int uiCount = arEvents.size();
  unsigned int uiSize = sizeof(ClipGeneratorData) + uiCount * sizeof(ClipEvent);
  void *pMem = MemoryManager::GetSingleton()->Allocate(uiSize, 0, false);
  ClipGeneratorData *pResult = 0;
  if (pMem) {
    ClipGeneratorData *pData = static_cast<ClipGeneratorData *>(pMem);
    new (&pData->BoundAnimationName) BSFixedString();
    pData->Speed = aSpeed;
    pData->CropStartTime = aCropStart;
    pData->BoundAnimationName = arBoundAnimationName;
    pData->EventCount = static_cast<unsigned char>(uiCount);
    pData->Mirrored = aMirrored;
    pData->Dynamic = aDynamic;
    ClipEvent *pEvent = pData->GetEvents();
    BSFixedString eventName;
    BSTTuple<float, bool> eventInfo(3.402823466e+38f, false);
    for (BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >::const_iterator iter =
             arEvents.begin(), iterEnd = arEvents.end();
         iter != iterEnd; ++iter, ++pEvent) {
      if (&*iter) {
        eventName = iter->first;
        eventInfo = iter->second;
      }
      new (pEvent) ClipEvent(eventName, eventInfo);
    }
    pResult = pData;
  }
  return pResult;
}
}   // namespace f4m_1416101f0

// @f4 0x141610de0
// `anonymous namespace'::ReadClipGeneratorDataIntoHashBinary   animationclipdatasingleton.cpp:921
namespace f4m_141610df0 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141610df0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps
// named by their offset)

namespace BSStringPool
{
    class Entry;
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d40, 0x141b41d70, 0x141b41e60; src: PDB 1.10.155 (its member). The kit's
// BSFixedString.h is flag-only and declares no destructor, so this private stand-in carries the PDB's members.
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& aRhs);
    ~BSFixedString();

    // Our own comparison, written from the game's copies (the PDB lists no such member): the pooled entries are compared.
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;    // 00
};

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int auiCRC;
        GenerateCRC(auiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), auiInitialValue);
        return auiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue)
    {
        return CRC(aData, auiInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey, QValue and SetValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TLookupKey& aKey, const TMappedValue& aValue) : Key(aKey), Value(aValue) {}

    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }
    void SetValue(const TMappedValue& aValue) { Value = aValue; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, the constructor,
// QKey, QValue, SetValue and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TStorage<TLookup, TStored>(aKey, aValue), pNext(apNext)
    {
    }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }
    void SetValue(const TStored& aValue) { TStorage<TLookup, TStored>::SetValue(aValue); }

    BSTScatterTableEntry* pNext;
};

class ScrapHeap;

// src: PDB 1.10.155 (class template BSTScatterTableScrapAllocator: pThreadScrapHeap)
extern void* DAT_141615900_scrap(ScrapHeap*, unsigned __int64);
extern void DAT_141616a60_scrapfree(ScrapHeap*, void*);
extern void* DAT_141619dc0_heap(unsigned __int64);
extern void DAT_141619dc0_heapfree(void*);

template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
    TEntry* AllocEntries(unsigned int count) { return static_cast<TEntry*>(DAT_141615900_scrap(pThreadScrapHeap, count * sizeof(TEntry))); }
    void FreeEntries(TEntry* p) { DAT_141616a60_scrapfree(pThreadScrapHeap, p); }
    ScrapHeap* pThreadScrapHeap;    // 00
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    TEntry* AllocEntries(unsigned int count) { return static_cast<TEntry*>(DAT_141619dc0_heap(count * sizeof(TEntry))); }
    void FreeEntries(TEntry* p) { DAT_141619dc0_heapfree(p); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
    unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the nested functor, HashToIndex, HashToEntry,
// GetAt, ConstructEntry, GetNewEntry and SetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) const {}
    };

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHashValue)
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, auiHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const KeyType& aKey, const ValueType& aValue)
    {
        if (apEntry)
            new (apEntry) EntryType(aKey, aValue, apNext);
    }

    EntryType* GetNewEntry(EntryType* apTable)
    {
        EntryType* pFree = 0;
        if (uiFree > 0)
        {
            do
            {
                uiLastFree = HashToIndex(uiLastFree - 1);
                EntryType* pCandidate = &apTable[uiLastFree];
                if (!pCandidate->pNext)
                    pFree = pCandidate;
            } while (!pFree);
            --uiFree;
        }
        return pFree;
    }

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
        TPrevFunc& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

class ClipGeneratorData;

// The heap table's SetAt instance (src: PDB 1.10.155): the game's copy is inlined at its use and has no out-of-line
// copy, so this one instance carries the primary's body as an explicit specialization.
template <>
template <>
inline bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, const ClipGeneratorData*,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, const ClipGeneratorData*,
        BSTScatterTableDefaultKVStorage> >, 8> >::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,
    const ClipGeneratorData*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, const ClipGeneratorData*,
        BSTScatterTableDefaultKVStorage> >, 8> >::NoOpPreviousValueFunctor>(
    BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, const ClipGeneratorData*,
        BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, const ClipGeneratorData*,
            BSTScatterTableDefaultKVStorage> >, 8> >::EntryType* apTable,
    unsigned int auiHashValue, const BSFixedString& aKey, const ClipGeneratorData* const& aValue,
    BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, const ClipGeneratorData*,
        BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, const ClipGeneratorData*,
            BSTScatterTableDefaultKVStorage> >, 8> >::NoOpPreviousValueFunctor& arPreviousValueHandler)
{
    typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, const ClipGeneratorData*,
        BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, const ClipGeneratorData*,
            BSTScatterTableDefaultKVStorage> >, 8> > KernelType;
    typedef KernelType::EntryType EntryType;

    if (apTable)
    {
        EntryType* pEntry = HashToEntry(apTable, auiHashValue);
        if (!pEntry->pNext)
        {
            ConstructEntry(pEntry, pTerminator, aKey, aValue);
            --uiFree;
            return true;
        }

        EntryType* pIter = pEntry;
        do
        {
            if (pIter->QKey() == aKey)
            {
                arPreviousValueHandler(pIter->QValue());
                pIter->SetValue(aValue);
                return true;
            }
            pIter = pIter->pNext;
        } while (pIter != pTerminator);

        EntryType* pFree = GetNewEntry(apTable);
        if (!pFree)
            return false;

        EntryType* pHome = HashToEntry(apTable, this->Hash(pEntry->QKey()));
        if (pEntry == pHome)
        {
            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
            pEntry->pNext = pFree;
        }
        else
        {
            EntryType* pPrev = pHome;
            while (pPrev->pNext != pEntry)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(EntryType), pEntry, sizeof(EntryType));
            pPrev->pNext = pFree;
            ConstructEntry(pEntry, pTerminator, aKey, aValue);
        }
        return true;
    }
    return false;
}

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the protected constructor and destructor,
// GetAtImpl, QContainsKeyImpl, SetAtImpl and the table; Rehash is declared only, where the game's copy is)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

protected:
    BSTScatterTableBase(unsigned int aSize);
    ~BSTScatterTableBase();

    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool QContainsKeyImpl(const KeyType& aKey) const
    {
        return this->GetAt(pTable, this->Hash(aKey), aKey) != 0;
    }

    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor aPreviousValueHandler;
        while (!this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler))
            Rehash();
        return true;
    }

    EntryType* pTable;

private:
    void Rehash();
};

// src: PDB 1.10.155 (class template BSTScatterTable: base and the forwarding constructor)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
    unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy,
                                         TAllocator, CHUNK> >
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy, TAllocator, CHUNK> >
        BaseType;

    BSTScatterTable(unsigned int aSize) : BaseType(aSize) {}
};

// src: PDB 1.10.155 (class template BSTDefaultScrapScatterTable: base and the forwarding constructor)
template <class TLookup, class TStored>
class BSTDefaultScrapScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
                                 BSTScatterTableDefaultHashPolicy<TLookup>,
                                 BSTScatterTableScrapAllocator<BSTScatterTableEntry<TLookup, TStored,
                                     BSTScatterTableDefaultKVStorage> >, 8>
{
public:
    typedef BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TLookup>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<TLookup, TStored, BSTScatterTableDefaultKVStorage> >, 8>
        BaseType;

    BSTDefaultScrapScatterTable(unsigned int aSize) : BaseType(aSize) {}
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base and the forwarding constructor)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
                            BSTScatterTableDefaultHashPolicy<TLookup>,
                            BSTScatterTableHeapAllocator<BSTScatterTableEntry<TLookup, TStored,
                                BSTScatterTableDefaultKVStorage> >, 8>
{
    typedef BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TLookup>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<TLookup, TStored, BSTScatterTableDefaultKVStorage> >, 8>
        BaseType;

    BSTDefaultScatterTable(unsigned int aSize) : BaseType(aSize) {}
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, the forwarding constructor, GetAt, QContainsKey and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType TableType;

    BSTHashMapBase(unsigned int aSize) : TableType(aSize) {}

    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const
    {
        return this->GetAtImpl(aKey, aValue);
    }

    bool QContainsKey(const typename TTraits::KeyType& aKey) const
    {
        return this->QContainsKeyImpl(aKey);
    }

    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue)
    {
        return this->SetAtImpl(aKey, aValue);
    }
};

// src: PDB 1.10.155 (struct template BSTTuple: the members and the constructors)
template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TFirst& aFirst, const TSecond& aSecond) : First(aFirst), Second(aSecond) {}

    TFirst First;    // 00
    TSecond Second;  // 04
};

// src: PDB 1.10.155 (class template BSTScrapHashMap: base and the forwarding constructor)
template <class TLookup, class TStored>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >
{
public:
    typedef BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > > BaseType;

    BSTScrapHashMap(unsigned int aSize) : BaseType(aSize) {}
};

// src: PDB 1.10.155 (class template BSTHashMap: base and the forwarding constructor)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
public:
    typedef BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > > BaseType;

    BSTHashMap(unsigned int aSize) : BaseType(aSize) {}
};

// src: PC_PDB_2019 0x1416101f0 (Create and its parameters); src: PDB 1.10.155 (class: the members; the size, 0x18)
class ClipGeneratorData
{
public:
    static ClipGeneratorData* Create(const BSFixedString& arBoundAnimationName,
        const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >& arEvents, float aSpeed, float aCropStart,
        bool aMirrored, bool aDynamic);

    BSFixedString BoundAnimationName;    // 00
    float Speed;                         // 08
    float CropStartTime;                 // 0c
    unsigned char EventCount;            // 10
    bool Mirrored;                       // 11
    bool Dynamic;                        // 12
};


extern unsigned int DAT_141615900_pow2(unsigned int);
extern char DAT_sentinel[24];
template <>
BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>>::BSTScatterTableBase(unsigned int aSize)
{
    unsigned int sz = aSize ? DAT_141615900_pow2(aSize) : 8;
    if (sz < 8) sz = 8;
    uiSize = sz; uiFree = sz; uiLastFree = 0;
    pTerminator = reinterpret_cast<EntryType*>(DAT_sentinel);
    pTable = AllocEntries(sz);
    if (pTable) for (unsigned int i = 0; i < sz; ++i) pTable[i].pNext = 0;
}

template <>
BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>>::~BSTScatterTableBase()
{
    if (pTable)
    {
        EntryType* pTerm = pTerminator;
        for (unsigned int i = 0; i < uiSize; ++i)
        {
            EntryType* pE = &pTable[i];
            if (pE->pNext)
            {
                EntryType* pCur = pE->pNext;
                while (pCur && pCur != pTerm)
                {
                    EntryType* pNext = pCur->pNext;
                    pCur->pNext = 0;
                    pCur = pNext;
                }
                pE->~EntryType();
                pE->pNext = 0;
            }
        }
        FreeEntries(pTable);
        pTable = 0;
    }
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    pTerminator = 0;
}

template <>
template <>
bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>>::NoOpPreviousValueFunctor>(
    EntryType* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const BSTTuple<float, bool>& aValue,
    NoOpPreviousValueFunctor& arPreviousValueHandler)
{
    if (!apTable || !uiSize)
        return false;
    EntryType* pEntry = HashToEntry(apTable, auiHashValue);
    if (!pEntry->pNext)
    {
        ConstructEntry(pEntry, pTerminator, aKey, aValue);
        --uiFree;
        return true;
    }
    EntryType* pIter = pEntry;
    do
    {
        if (pIter->QKey() == aKey)
        {
            arPreviousValueHandler(pIter->QValue());
            pIter->SetValue(aValue);
            return true;
        }
        pIter = pIter->pNext;
    } while (pIter && pIter != pTerminator);

    EntryType* pFree = GetNewEntry(apTable);
    if (!pFree)
        return false;

    EntryType* pHome = HashToEntry(apTable, Hash(pEntry->QKey()));
    if (pEntry == pHome)
    {
        ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
        pEntry->pNext = pFree;
    }
    else
    {
        EntryType* pPrev = pHome;
        while (pPrev && pPrev->pNext != pEntry)
            pPrev = pPrev->pNext;
        if (!pPrev)
            return false;
        memcpy_s(pFree, sizeof(EntryType), pEntry, sizeof(EntryType));
        pPrev->pNext = pFree;
        ConstructEntry(pEntry, pTerminator, aKey, aValue);
    }
    return true;
}

template <>
void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>>::Rehash()
{
    unsigned int oldSz = uiSize; EntryType* oldTbl = pTable;
    unsigned int newSz = oldSz ? oldSz * 2 : 8;
    EntryType* newTbl = AllocEntries(newSz);
    if (!newTbl) return;
    for (unsigned int i = 0; i < newSz; ++i) newTbl[i].pNext = 0;
    pTable = newTbl; uiSize = newSz; uiFree = newSz; uiLastFree = 0;
    if (oldTbl) {
        for (unsigned int i = 0; i < oldSz; ++i) {
            if (oldTbl[i].pNext) {
                EntryType* pEntry = HashToEntry(pTable, Hash(oldTbl[i].QKey()));
                if (!pEntry->pNext) { ConstructEntry(pEntry, pTerminator, oldTbl[i].QKey(), oldTbl[i].QValue()); --uiFree; }
                else {
                    EntryType* pFree = GetNewEntry(pTable);
                    if (pFree) { ConstructEntry(pFree, pEntry->pNext, oldTbl[i].QKey(), oldTbl[i].QValue()); pEntry->pNext = pFree; }
                }
                oldTbl[i].~EntryType();
            }
        }
        FreeEntries(oldTbl);
    }
}

// @f4-second-body 0x1416101f0
ClipGeneratorData* ClipGeneratorData::Create(const BSFixedString& arBoundAnimationName,
    const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >& arEvents, float aSpeed, float aCropStart,
    bool aMirrored, bool aDynamic)
{
    ClipGeneratorData* pData = static_cast<ClipGeneratorData*>(MemoryManager::Instance().Allocate(sizeof(ClipGeneratorData), 0, false));
    if (!pData) return 0;
    new (&pData->BoundAnimationName) BSFixedString(arBoundAnimationName);
    pData->Speed = aSpeed;
    pData->CropStartTime = aCropStart;
    pData->EventCount = 0;
    pData->Mirrored = aMirrored;
    pData->Dynamic = aDynamic;
    BSTTuple<float, bool> v1;
    if (arEvents.GetAt(arBoundAnimationName, v1))
    {
        pData->Speed = v1.First;
        pData->Mirrored = v1.Second;
        ++pData->EventCount;
    }
    BSFixedString k2("clip");
    BSTTuple<float, bool> v2;
    if (arEvents.GetAt(k2, v2))
    {
        pData->CropStartTime = v2.First;
        pData->Dynamic = v2.Second;
        ++pData->EventCount;
    }
    BSFixedString k3("loop");
    BSTTuple<float, bool> v3;
    if (arEvents.GetAt(k3, v3))
    {
        pData->Speed += v3.First;
        ++pData->EventCount;
    }
    void* pBuf = MemoryManager::Instance().Allocate(sizeof(BSTTuple<float, bool>) * (pData->EventCount + 1), 0, false);
    if (pBuf)
    {
        BSTTuple<float, bool>* pArr = static_cast<BSTTuple<float, bool>*>(pBuf);
        for (unsigned int i = 0; i < pData->EventCount; ++i)
            new (&pArr[i]) BSTTuple<float, bool>(aSpeed, aMirrored);
        MemoryManager::Instance().Deallocate(pBuf, false);
    }
    return pData;
}

// src: PDB 1.10.155 (class NiBinaryStream: the bases, the members, the virtual functions in slot order and Read)
class NiBinaryStream
{
public:
    struct BufferInfo
    {
        void* pvBuffer;                      // 00
        unsigned __int64 uiTotalSize;        // 08
        unsigned __int64 uiBufferAllocSize;  // 10
        unsigned __int64 uiBufferReadSize;   // 18
        unsigned __int64 uiBufferPos;        // 20
        unsigned __int64 uiStreamPos;        // 28
    };

    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 aPosition);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arBufferInfo);
    virtual unsigned __int64 DoRead(void* apData, unsigned __int64 auiSize);
    virtual unsigned __int64 DoWrite(const void* apData, unsigned __int64 auiSize);

    template <class T> void Read(T& arData) { m_uiAbsoluteCurrentPos += DoRead(&arData, sizeof(T)); }

    unsigned __int64 m_uiAbsoluteCurrentPos;    // 08
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    class Stream;

    // src: PDB 1.10.155 (enumeration ErrorCode: the enumerators)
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
}

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (class BSResourceNiBinaryStream: the base, the members, the virtual functions in slot order and
// GetLine; the size, 0x30)
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    class BufferType;

    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 aPosition);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arBufferInfo);
    virtual unsigned __int64 DoRead(void* apData, unsigned __int64 auiSize);
    virtual unsigned __int64 DoWrite(const void* apData, unsigned __int64 auiSize);

    unsigned int GetLine(char* apDest, unsigned int auiBufferSize, int aiDelim);

    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;    // 10
    BufferType* pBuffer;                                                               // 18
    unsigned __int64 uiStreamPos;                                                      // 20
    BSResource::ErrorCode eLastError;                                                  // 28
};

// src: PC_PDB_2019 0x141b13c20
namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}

// SaveLoadBinaryHelpers::LoadFixedString (src: PDB 1.10.155): the shared map has no name at this address.
void SaveLoadBinaryHelpers_LoadFixedString(NiBinaryStream& arStream, BSFixedString& arFixedString);

namespace
{

    // src: PC_PDB_2019 0x141610df0
    void ReadClipGeneratorDataIntoHashBinary(const unsigned int aVersion,
        BSResourceNiBinaryStream& arGeneratorDataFile,
        BSTHashMap<BSFixedString, const ClipGeneratorData*, BSTDefaultScatterTable>& arClipGeneratorData)
    {
        unsigned int uinumGeneratorData = 0;
        arGeneratorDataFile.Read(uinumGeneratorData);

        for (unsigned int uiGeneratorIndex = 0; uiGeneratorIndex < uinumGeneratorData; ++uiGeneratorIndex)
        {
            BSFixedString generatorName;
            SaveLoadBinaryHelpers_LoadFixedString(arGeneratorDataFile, generatorName);
            BSFixedString boundAnimName;
            SaveLoadBinaryHelpers_LoadFixedString(arGeneratorDataFile, boundAnimName);

            float speedMult = 1.0f;
            arGeneratorDataFile.Read(speedMult);
            float startCropTime = 0;
            arGeneratorDataFile.Read(startCropTime);
            float endCropTime = 0;
            arGeneratorDataFile.Read(endCropTime);

            bool mirrored = false;
            arGeneratorDataFile.Read(mirrored);
            bool dynamic = false;
            arGeneratorDataFile.Read(dynamic);

            unsigned int uinumEvents = 0;
            arGeneratorDataFile.Read(uinumEvents);
            BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> > eventsMap(uinumEvents);

            for (unsigned int uiEventIndex = 0; uiEventIndex < uinumEvents; ++uiEventIndex)
            {
                BSFixedString fixedEventString;
                SaveLoadBinaryHelpers_LoadFixedString(arGeneratorDataFile, fixedEventString);
                float eventTime = 0;
                arGeneratorDataFile.Read(eventTime);
                bool brelativeToEnd = false;
                if (aVersion >= 4)
                    arGeneratorDataFile.Read(brelativeToEnd);

                if (!eventsMap.QContainsKey(fixedEventString))
                    eventsMap.SetAt(fixedEventString, BSTTuple<float, bool>(eventTime, brelativeToEnd));
            }

            // Kept across the calls below.
            const ClipGeneratorData* pcCreatedData = ClipGeneratorData::Create(boundAnimName, eventsMap, speedMult,
                startCropTime, mirrored, dynamic);
            const ClipGeneratorData* pcOldData = 0;
            if (arClipGeneratorData.GetAt(generatorName, pcOldData) && pcOldData)
                delete pcOldData;
            arClipGeneratorData.SetAt(generatorName, pcCreatedData);
        }
    }
}
}   // namespace f4m_141610df0

// @f4 0x141613650
// BSTArray<`anonymous namespace'::AnimBoundDataTemp,BSScrapArrayAllocator>::ConstructItems<char const *,float,BSScrapArray<BSTTuple<float,NiPoint3> > &,BSScrapArray<BSTTuple<float,NiQuaternion> > &,BSSc   bstarray.inl:1408
namespace f4m_141613660 {
class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*, const char*);
extern void BSTArrayBase_ctor(BSTArrayBase*);

class BSFixedString {
    const char* data;
public:
    explicit BSFixedString(const char* name) { BSFixedString_ctor(this, name); }
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3, class P4>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3, P4);
public:
    BSTArray() { BSTArrayBase_ctor(this); }
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    void Swap(BSScrapArray& other) {
        std::swap(this->size, other.size);
        std::swap(this->pScrapHeap, other.pScrapHeap);
        std::swap(this->pBuffer, other.pBuffer);
        std::swap(this->uiAllocSize, other.uiAllocSize);
    }
};

template<class K, class V> struct BSTTuple;
class NiPoint3;
class NiQuaternion;

namespace {
typedef BSScrapArray<BSTTuple<float, NiPoint3> > Translations;
typedef BSScrapArray<BSTTuple<float, NiQuaternion> > Rotations;
typedef BSScrapArray<BSTTuple<float, BSFixedString> > Events;

struct AnimBoundDataTemp {
    BSFixedString name;
    float duration;
    Translations translations;
    Rotations rotations;
    Events events;

    AnimBoundDataTemp(const char* clipName, float clipDuration, Translations& positions,
                      Rotations& orientations, Events& annotations)
        : name(clipName), duration(clipDuration) {
        translations.Swap(positions);
        rotations.Swap(orientations);
        events.Swap(annotations);
    }
};
}

template<> template<>
// src: PC_PDB_2019 0x141613660
void BSTArray<AnimBoundDataTemp, BSScrapArrayAllocator>::ConstructItems<
    const char*, float, Translations&, Rotations&, Events&>(
        unsigned aiStartIndex, unsigned aiCount, const char* aP0, float aP1,
        Translations& aP2, Rotations& aP3, Events& aP4)
{
    AnimBoundDataTemp* next = static_cast<AnimBoundDataTemp*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) AnimBoundDataTemp(aP0, aP1, aP2, aP3, aP4);
}
}   // namespace f4m_141613660

// @f4 0x141613820
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::DirectoryForEachStream<<lambda_725dab737ecdd42544bc25696dabb612> >   bsresourceentrydb.h:1029
namespace f4m_141613830 {
struct RefCountedEntry
{
    virtual void DeleteThis(uint32_t flags);

    uint32_t unk08;
    long refCount;  // upper 20 bits count references

    void DecRef()
    {
        long oldValue = refCount;
        long expected;
        long newValue;
        do {
            expected = oldValue;
            newValue = expected - 0x1000;
            oldValue = _InterlockedCompareExchange(&refCount, newValue, expected);
        } while (oldValue != expected);
        if ((newValue & 0xFFFFF000) == 0) {
            DeleteThis(1);
        }
    }
};

struct EntryPtr
{
    RefCountedEntry* ptr;

    EntryPtr() : ptr(0) {}
    ~EntryPtr()
    {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct QueryRange
{
    uint32_t begin;
    uint32_t end;
};

QueryRange* BSResource_FileID_ctor(QueryRange* range, uint32_t begin, uint32_t end);

struct QueryKey
{
    QueryRange range;
    uint32_t type;

    QueryKey()
    {
        range.begin = 0;
        range.end = 0;
        type = 0;
    }

    explicit QueryKey(uint32_t a_type)
    {
        BSResource_FileID_ctor(&range, 0, 0);
        type = a_type;
    }
};

struct QueryData;

struct Query;
Query* BSResource_SDirectory2_GetReader(Query* query);
void SDirectory2_HandlePolicy_ReleaseReader(QueryData* data);

struct Query
{
    QueryData* data;

    Query() { BSResource_SDirectory2_GetReader(this); }
    ~Query() { SDirectory2_HandlePolicy_ReleaseReader(data); }
};


void BSResource_SDirectory2_Goto(QueryData* data, QueryKey* filter);
bool BSResource_SDirectory2_Next(QueryData* data, QueryKey* key, EntryPtr* entry);
void lambda_725dab73_op_call(void* target, QueryKey* key, EntryPtr* entry);

uint32_t BSResource_EntryDBBase_DirectoryForEachStream(void* self, uint32_t type, void* target)
{
    QueryKey key;
    EntryPtr entry;
    Query query;
    uint32_t none = 1;
    QueryKey filter(type);
    BSResource_SDirectory2_Goto(query.data, &filter);

    while (BSResource_SDirectory2_Next(query.data, &key, &entry) && key.type == type) {
        lambda_725dab73_op_call(target, &key, &entry);
        none = 0;
    }
    return none;
}
}   // namespace f4m_141613830

// @f4 0x1416182d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,LoadedGraphData const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:209
namespace f4m_1416182e0 {
// Placement-constructs a named entry: a BSFixedString name, a copied 8-byte value and an owner pointer.

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& a_rhs);

    const char* data;
};

struct NamedEntry
{
    NamedEntry(void* a_owner, const BSFixedString& a_name, const uint64_t& a_value) :
        name(a_name),
        value(a_value),
        owner(a_owner)
    {
    }

    BSFixedString name;
    uint64_t value;
    void* owner;
};

void BSTScatterTableKernel_ConstructEntry(void* a_memory, void* a_owner, const BSFixedString& a_name, const uint64_t& a_value)
{
    new (a_memory) NamedEntry(a_owner, a_name, a_value);
}
}   // namespace f4m_1416182e0
