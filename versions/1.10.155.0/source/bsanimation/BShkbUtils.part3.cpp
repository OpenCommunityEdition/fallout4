#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <type_traits>
#include "BSNonReentrantSpinLock.h"
#include <string.h>

// @f4 0x141703040
// BShkbUtils::PerformOncePerLoadBehaviorOperations   bshkbutils.cpp:309
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141703050 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

struct hkStringMapOperations {};
template <class Operations, class Allocator>
class hkCachedHashMap {
  void *m_elem;
  int m_numElems, m_hashMod;
  Operations m_operations;

public:
  hkCachedHashMap(Operations);
  ~hkCachedHashMap();
};
class hkbSymbolIdMap;
class hkbSymbolLinker {
  hkArray<hkStringPtr, hkContainerHeapAllocator> m_idToNameMap;
  hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameToIdMap;

public:
  hkbSymbolIdMap *link(const hkStringPtr *symbols, int count);
  hkbSymbolLinker() : m_nameToIdMap(hkStringMapOperations()) {}
};
class hkbSymbolIdMap : public hkReferencedObject {};
class hkbBehaviorGraphStringData {
public:
  char objectState[16];
  hkArray<hkStringPtr> m_eventNames, m_attributeNames, m_variableNames, m_characterPropertyNames;
};
class hkbBehaviorGraphData {
public:
  char graphData[0x68];
  hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};
class hkbBehaviorGraph {
public:
  char graphState[0xc8];
  hkRefPtr<hkbBehaviorGraphData> m_data;
};
struct LoadedBehavior {
  hkbBehaviorGraph *behavior;
};
// The allocator stores the capacity flag and the inline or heap buffer together.
template <class T, int N> struct SmallArrayBuffer {
  unsigned uiAllocSize : 31;
  unsigned bLocal : 1;
  union {
    T *pData;
    T local[N];
  };
  T &GetAt(const unsigned &index) { return (bLocal ? local : pData)[index]; }
};
template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
public:
  T &operator[](unsigned index) {
    typedef SmallArrayBuffer<T, N> Buffer;
    Buffer &storage = *reinterpret_cast<Buffer *>(this->ExtendedBuffer);
    return storage.GetAt(index);
  }
};
class hkbCharacterStringData {
public:
  char fileAndAnimationNames[0x50];
  hkArray<hkStringPtr> m_characterPropertyNames;
  char filenames[0xb8 - 0x60];
  hkStringPtr m_behaviorFilename;
};
class hkbCharacterData {
public:
  char characterData[0xb0];
  hkRefPtr<hkbCharacterStringData> m_stringData;
};
class hkbCharacterSetup {
public:
  char setup[0x40];
  hkRefPtr<hkbCharacterData> m_data;
};
namespace BShkbHkxDBUtils { const BSFixedString &QhkxDBDataName(); }
namespace BSResource {
struct EntryBase {};
class EntryDBBaseUtil {
public:
  static bool ReleaseEntryAction(EntryBase *);
};
}
class FixedLengthMemoryManagementPol {};
template <class T, int N, class Policy>
class BSStringT : public Policy {
  T buffer[N];
public:
  bool Set(const char *, unsigned __int64);
  char *pString;
  unsigned short sLen, sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() { pString = 0; }
  const char *c_str() const { return pString ? pString : ""; }
  unsigned Length() const { return sLen == 0xffff ? static_cast<unsigned>(strlen(pString)) : sLen; }
  void SetAt(size_t index, char value) {
    if (pString && index < Length()) {
      pString[index] = value;
      if (!value)
        sLen = (unsigned short)(index < 0xffff ? index : 0xffff);
    }
  }
};
template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};
namespace FilePathUtilities {
bool Join(const char *, const char *, BSStaticStringT<260> &);
bool NormPath(const char *, BSStaticStringT<260> &, bool);
}
namespace BShkbHkxDB {
struct NameContext {
  char buffer[260];
  const char *normalized;
  NameContext(const char *);
};
struct DBTraits {
  class ArgsType {
  public:
    void *stream;
    BSFixedString name;
    ArgsType() : stream(0), name(BShkbHkxDBUtils::QhkxDBDataName()) {}
  };
};
} // namespace BShkbHkxDB
namespace BSResource {
struct ID {
  unsigned dir, file, extension;
  ID(const char *);
};
enum ErrorCode { Success = 0 };
template <class Traits> class EntryDB;
template <class Traits, class Database> struct EntryDBTraits { struct CArgs; };
template <class T, class Args> class Entry : public EntryBase {};
template <class E> class EntryQueue {
  void *slots[3];
public:
  void Push(E *);
};
template <class E, class Database> class RHandleType {
  E *entry;
public:
  RHandleType() : entry(0) {}
  ~RHandleType() {
    E *released = entry;
    if (released) {
      Database *db = Database::Instance();
      if (EntryDBBaseUtil::ReleaseEntryAction(released))
        db->releaseQueue.Push(released, 31);
    }
  }
};
} // namespace BSResource

class BSAnimationDBData;
namespace BShkbHkxDB {
typedef BSResource::EntryDB<DBTraits> Database;
typedef BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<DBTraits, Database>::CArgs> AnimationEntry;
typedef BSResource::RHandleType<AnimationEntry, Database> RootHandle;
BSResource::ErrorCode Request(const BSResource::ID &, RootHandle &, bool, unsigned, const DBTraits::ArgsType &);
}

extern BShkbHkxDB::Database *DAT_1438ccfd0;
namespace BSResource {
template <> class EntryDB<BShkbHkxDB::DBTraits> {
  char cacheData[0x22700];
public:
  static EntryDB *Instance() { return DAT_1438ccfd0; }
  struct BucketQueue {
    EntryQueue<BShkbHkxDB::AnimationEntry> queues[32];
    volatile unsigned step;
    void Push(BShkbHkxDB::AnimationEntry *entry, unsigned delay) {
      delay += step;
      delay &= 31;
      queues[delay].Push(entry);
    }
  } releaseQueue;
};
}

// LinkOrBlockUntilLinked receives the root handle and graph array before the four linker inputs.
extern bool LinkOrBlockUntilLinked_f(BShkbHkxDB::RootHandle &, BSTSmallArray<LoadedBehavior, 1> &,
                          hkbCharacterSetup &, hkbSymbolLinker &, hkbSymbolLinker &, hkbSymbolLinker &);

namespace BShkbUtils {
// src: PC_PDB_2019 0x141703050
hkbSymbolIdMap *PerformOncePerLoadBehaviorOperations(BSTSmallArray<LoadedBehavior, 1> &arUniqueGraphA, const char *apRootPath,
                                                     hkbCharacterSetup &arCharacterSetup, hkbSymbolLinker &arEventLinker, hkbSymbolLinker &arVariableLinker) {
  hkbSymbolLinker characterPropertySymbolLinker;
  BShkbHkxDB::RootHandle rootHandle;
  BSStaticStringT<260> sassetPath, snormAssetPath;
  if (arCharacterSetup.m_data && arCharacterSetup.m_data->m_stringData)
    FilePathUtilities::Join(apRootPath, arCharacterSetup.m_data->m_stringData->m_behaviorFilename.cString(), sassetPath);
  if (!FilePathUtilities::NormPath(sassetPath.c_str(), snormAssetPath, true))
    snormAssetPath.Set(sassetPath.c_str(), 0);
  {
    size_t last = snormAssetPath.Length() - size_t(1);
    snormAssetPath.SetAt(last, 't');
  }
  BShkbHkxDB::NameContext rootBehaviorCtx(snormAssetPath.c_str());
  BSResource::ID idOfRoot(rootBehaviorCtx.normalized);
  BSResource::ErrorCode requestResult;
  {
    BShkbHkxDB::DBTraits::ArgsType args;
    requestResult = BShkbHkxDB::Request(idOfRoot, rootHandle, false, 0, args);
  }
  if (requestResult != BSResource::Success) {
    size_t last = snormAssetPath.Length() - size_t(1);
    snormAssetPath.SetAt(last, 'x');
    BShkbHkxDB::NameContext rootBehaviorHKXCtx(snormAssetPath.c_str());
    BSResource::ID hkxIdOfRoot(rootBehaviorHKXCtx.normalized);
    BShkbHkxDB::DBTraits::ArgsType args;
    BShkbHkxDB::Request(hkxIdOfRoot, rootHandle, false, 0, args);
  }
  if (LinkOrBlockUntilLinked_f(rootHandle, arUniqueGraphA, arCharacterSetup, arEventLinker, arVariableLinker, characterPropertySymbolLinker)) {
    for (unsigned i = 0; i < arUniqueGraphA.size; ++i) {
      if (!arUniqueGraphA[i].behavior)
        continue;
      hkbBehaviorGraphData *data = arUniqueGraphA[i].behavior->m_data;
      if (!data || !data->m_stringData)
        continue;
      const hkbBehaviorGraphStringData *strings = data->m_stringData;
      hkRefPtr<hkbSymbolIdMap> map;
      map.setAndDontIncrementRefCount(arVariableLinker.link(strings->m_variableNames.begin(), strings->m_variableNames.getSize()));
      map.setAndDontIncrementRefCount(arEventLinker.link(strings->m_eventNames.begin(), strings->m_eventNames.getSize()));
      map.setAndDontIncrementRefCount(characterPropertySymbolLinker.link(strings->m_characterPropertyNames.begin(), strings->m_characterPropertyNames.getSize()));
    }
  }
  if (arCharacterSetup.m_data && arCharacterSetup.m_data->m_stringData) {
    const hkArray<hkStringPtr> &names = arCharacterSetup.m_data->m_stringData->m_characterPropertyNames;
    return characterPropertySymbolLinker.link(names.begin(), names.getSize());
  }
  return 0;
}
} // namespace BShkbUtils
}   // namespace f4m_141703050
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1417043e0
// BShkbUtils::CreateStateArrayFromVariables   bshkbutils.cpp:716
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1417043f0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class hkbVariableValueSet;
class hkbBehaviorGraph {
public:
    char graphData[0x110];
    hkbVariableValueSet* m_variableValueSet;
    char runtimeState[0x92];
    bool m_isActive;

    void initVariablesBeforeActivate();
    hkbVariableValueSet* accessVariableValues() { return m_variableValueSet; }
    bool isActive() const { return m_isActive; }
};

namespace BSContainer {
    enum ForEachResult : int { kStop, kContinue };
}

template<class K, class V> struct BSTDefaultScatterTable;
template<class K, class V, template<class, class> class Table>
class BSTHashMap {
    struct Entry {
        K key;
        V value;
        Entry* next;
    };
    char hashState[12];
    unsigned capacity;
    char scatterState[24];
    Entry* entries;

    static bool IsEmpty(Entry* cur, Entry* end) { return cur < end && !cur->next; }

public:
    template<class F> void ForEach(F& visit) const {
        Entry* cur = 0;
        Entry* limit = 0;
        if (entries) {
            cur = entries;
            limit = entries + capacity;
            while (IsEmpty(cur, limit))
                ++cur;
        }
        Entry* end = entries ? entries + capacity : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (cur != end && result == BSContainer::kContinue) {
            result = visit(cur->key, cur->value);
            do {
                ++cur;
            } while (cur < limit && !cur->next);
        }
    }
};

class BSTObjectArenaScrapAllocBase {
    void* pScrapHeap;
public:
    BSTObjectArenaScrapAllocBase();
};

struct StateEntry {
    BSFixedString name;
    unsigned index;
};

class ChunkQueue_14170be70 : public BSTObjectArenaScrapAllocBase {
    struct Page {
        StateEntry entries[32];
        Page* next;
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    StateEntry* pCurrAddPos;
    StateEntry* pCurrHeadPos;
    unsigned Size;

public:
    ChunkQueue_14170be70()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~ChunkQueue_14170be70();

    struct Iterator {
        StateEntry* entry;
        Page* page;
        Iterator(StateEntry* p, Page* b) : entry(p), page(b) {}
        Iterator(const Iterator& other) : entry(other.entry), page(other.page) {}
        void advance() {
            ++entry;
            if (entry >= page->entries + 32) {
                page = page->next;
                if (page)
                    entry = page->entries;
            }
        }
    };

    Iterator end() const {
        StateEntry* limit = pCurrAddPos;
        if (pCurr && limit >= pCurr->entries + 32 && pCurr->next)
            limit = pCurr->next->entries;
        return Iterator(limit, 0);
    }
    Iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
};

typedef BSTArray<BSFixedString, BSTArrayHeapAllocator> StateArray;
extern bool BSTArray_SetSize(StateArray* self, unsigned aiNewSize);

namespace BShkbUtils {
    class CreateStateArrayFunctor {
    public:
        ChunkQueue_14170be70 states;
        hkbVariableValueSet* values;
        int maxIndex;
        explicit CreateStateArrayFunctor(hkbVariableValueSet* set) : values(set), maxIndex(-1) {}
        BSContainer::ForEachResult operator()(const BSFixedString& arVariableName, int aiVariableID);
    };

    // src: PC_PDB_2019 0x1417043f0
    void CreateStateArrayFromVariables(hkbBehaviorGraph& arhkbBehaviorGraph,
                                       const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& armVariableToID,
                                       StateArray& arPossibleStatesA) {
        hkbBehaviorGraph* graph = &arhkbBehaviorGraph;
        hkbVariableValueSet* values = graph ? graph->accessVariableValues() : 0;
        if (!values) {
            if (!graph || graph->isActive())
                return;
            graph->initVariablesBeforeActivate();
            values = graph->accessVariableValues();
            if (!values)
                return;
        }

        CreateStateArrayFunctor functor(values);
        armVariableToID.ForEach(functor);
        if (functor.maxIndex >= 0) {
            BSTArray_SetSize(&arPossibleStatesA, functor.maxIndex + 1);
            ChunkQueue_14170be70::Iterator it = functor.states.begin();
            ChunkQueue_14170be70::Iterator end = functor.states.end();
            for (; it.entry != end.entry; it.advance())
                static_cast<BSFixedString*>(arPossibleStatesA.data)[it.entry->index] = it.entry->name;
        }
    }
}
}   // namespace f4m_1417043f0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141705420
// BShkbUtils::ConvertAnimationAnnotations   bshkbutils.cpp:1183
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141705430 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 BShkbUtils::ConvertAnimationAnnotations 0x141705430 (BShkbUtils.obj)

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class Key, class Value>
struct BSTDefaultScatterTable
{
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    __forceinline bool GetAt(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        const Entry* pFound = 0;
        if (pEntries)
        {
            size_t uiIndex = static_cast<size_t>(uiCapacity - 1) & uiHash;
            const Entry* pEntry = &pEntries[uiIndex];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = (pFound != 0);
        if (bFound)
        {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t pad20;
    Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>
{
};

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload() {}

protected:
    hkbEventPayload() {}
};

class hkbStringEventPayload : public hkbEventPayload
{
public:
    hkbStringEventPayload() {}
    virtual ~hkbStringEventPayload();

    hkStringPtr m_data;
};

class hkbEventBase
{
public:
    __forceinline hkbEventBase()
        : m_id(-1)
        , m_payload(0)
    {
    }

    __forceinline hkbEventBase(int id, hkbEventPayload* payload = 0)
        : m_id(id)
        , m_payload(payload)
    {
    }

    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty()
        : hkbEventBase()
    {
    }

    __forceinline hkbEventProperty(int id)
        : hkbEventBase(id, 0)
    {
    }

    __forceinline hkbEventProperty(int id, hkbEventPayload* payload)
        : hkbEventBase(id, 0)
    {
        setPayload(payload);
    }

    __forceinline hkbEventProperty(const hkbEventProperty& other)
        : hkbEventBase(other.m_id, 0)
    {
        setPayload(other.m_payload);
    }

    __forceinline ~hkbEventProperty()
    {
        if (m_payload)
        {
            m_payload->removeReference();
        }
        m_payload = 0;
    }

    __forceinline void operator=(const hkbEventProperty& other)
    {
        m_id = other.m_id;
        setPayload(other.m_payload);
    }

    __forceinline void setPayload(hkbEventPayload* payload)
    {
        if (payload)
        {
            payload->addReference();
        }
        if (m_payload)
        {
            m_payload->removeReference();
        }
        m_payload = payload;
    }
};

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
};

class hkaAnnotationTrack
{
public:
    struct Annotation
    {
        float m_time;
        hkStringPtr m_text;
    };

    hkStringPtr m_trackName;
    hkArray<Annotation, hkContainerHeapAllocator> m_annotations;
};

class hkaAnimation : public hkReferencedObject
{
public:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
    hkArray<short, hkContainerHeapAllocator> m_transformTrackToBoneIndices;
    hkArray<short, hkContainerHeapAllocator> m_floatTrackToFloatSlotIndices;
    hkArray<short, hkContainerHeapAllocator> m_partitionIndices;
    signed char m_blendHint;
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    struct Trigger
    {
        float m_time;
        hkbEventProperty m_event;
    };

    hkRefPtr<hkaAnimationBinding> m_binding;
    hkArray<Trigger, hkContainerHeapAllocator> m_triggers;
};

namespace BShkbUtils
{
    void ConvertAnimationAnnotations(
        const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& arEventMap,
        hkbAnimationBindingWithTriggers& arBindingWithTriggers,
        const char*,
        const char*)
    {
        if (arBindingWithTriggers.m_binding)
        {
            const hkaAnimation* pAnimation = arBindingWithTriggers.m_binding->m_animation;
            if (pAnimation)
            {
                unsigned int uiTrackCount = static_cast<unsigned int>(pAnimation->m_annotationTracks.getSize());
                for (unsigned int uiTrack = 0; uiTrack < uiTrackCount; ++uiTrack)
                {
                    const hkaAnnotationTrack& rTrack = pAnimation->m_annotationTracks[uiTrack];
                    unsigned int uiAnnotationCount = static_cast<unsigned int>(rTrack.m_annotations.getSize());
                    for (unsigned int uiAnnotation = 0; uiAnnotation < uiAnnotationCount; ++uiAnnotation)
                    {
                        const hkaAnnotationTrack::Annotation& rAnnotation = rTrack.m_annotations[uiAnnotation];
                        BSFixedString kEventName(rAnnotation.m_text.cString());
                        int iEventId;
                        if (arEventMap.GetAt(kEventName, iEventId))
                        {
                            hkbAnimationBindingWithTriggers::Trigger kTrigger;
                            kTrigger.m_time = rAnnotation.m_time;
                            kTrigger.m_event = hkbEventProperty(iEventId);
                            arBindingWithTriggers.m_triggers.pushBack(kTrigger);
                        }
                        else
                        {
                            const char* pDot = strchr(rAnnotation.m_text.cString(), '.');
                            if (pDot)
                            {
                                char cBuffer[260];
                                strncpy_s(
                                    cBuffer,
                                    static_cast<size_t>(pDot - rAnnotation.m_text.cString()) + 1,
                                    rAnnotation.m_text.cString(),
                                    static_cast<size_t>(pDot - rAnnotation.m_text.cString()));
                                cBuffer[pDot - rAnnotation.m_text.cString()] = '\0';
                                BSFixedString kPrefixEventName(cBuffer);
                                if (arEventMap.GetAt(kPrefixEventName, iEventId))
                                {
                                    hkRefPtr<hkbStringEventPayload> spPayload;
                                    spPayload.setAndDontIncrementRefCount(new hkbStringEventPayload());
                                    spPayload->m_data = pDot + 1;
                                    hkbAnimationBindingWithTriggers::Trigger kTrigger;
                                    kTrigger.m_time = rAnnotation.m_time;
                                    kTrigger.m_event = hkbEventProperty(iEventId, spPayload);
                                    arBindingWithTriggers.m_triggers.pushBack(kTrigger);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_141705430
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1417064a0
// `anonymous namespace'::BSResourceAssetLoader::loadAsset   bshkbutils.cpp:1852
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1417064b0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern const char DAT_142c4bb83[];  // the empty string

// src: PDB 1.10.155 (class hkClass: member m_name, getName; the size, 0x50)
class hkClass
{
public:
	const char* getName() const;

	const char* m_name;  // 00
	uint8_t unknown008[0x48];
};

struct hkStreamReader;
struct hkTypeInfoRegistry;

// src: PDB 1.10.155 (class hkRootLevelContainer: member and findObjectByType; the size, 0x10)
class hkRootLevelContainer
{
public:
	void* findObjectByType(const char* apTypeName, const void* apContext) const;

	uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (class template FixedLengthMemoryManagementPol: member)
template <class T, unsigned int N>
class FixedLengthMemoryManagementPol
{
public:
	T pMemberString[N];
};

// src: PDB 1.10.155 (class template BSStringT over the fixed policy: bases, members, QString, QLength, SetChar, Set; the size, 0x118)
template <class T, unsigned int N, template <class, unsigned int> class TPolicy>
class BSStringT : private TPolicy<T, N>
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
	~BSStringT() {}

	const char* QString() const { return pString ? pString : DAT_142c4bb83; }
	unsigned int QLength() const { return sLen == 0xffff ? static_cast<unsigned int>(strlen(pString)) : sLen; }
	void SetChar(unsigned __int64 aIndex, const char& aChar)
	{
		if (pString && aIndex < QLength())
		{
			pString[aIndex] = aChar;
			if (aChar == '\0')
				sLen = aIndex <= 0xffff ? static_cast<unsigned short>(aIndex) : static_cast<unsigned short>(0xffff);
		}
	}
	bool Set(const char* apString, unsigned __int64 auiLength);

	char* pString;                // 108
	unsigned short sLen;          // 110
	unsigned short sMaxLen;       // 112
	uint8_t unknown114[0x4];
};

// src: PDB 1.10.155 (class template BSStaticStringT: base)
template <unsigned int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
public:
	BSStaticStringT() {}
};

namespace FilePathUtilities
{
	// src: PC_PDB_2019 0x141b456b0
	bool Join(const char* apPath1, const char* apPath2, BSStaticStringT<260>& arOutPath);
	// src: PC_PDB_2019 0x141b459d0
	bool NormPath(const char* apPath, BSStaticStringT<260>& arOutPath, bool abResolve);
}

class BSAnimationDBData;

namespace BSResource
{
	enum ErrorCode
	{
	};

	struct Stream;

	class BSTSmartPointerIntrusiveRefCount;

	template <class T, class TWrap>
	class BSTSmartPointer;

	struct EntryBase
	{
		struct ID
		{
			uint8_t unknown000[0xc];
		};
		ID NameID;                                  // 00
		unsigned int Ctrl;                          // 0c
		void* pStream;                              // 10
	};

	template <class TData, class TCArgs>
	class Entry : public EntryBase
	{
	public:
		Entry* pNext;                               // 18
		TData Data;                                 // 20
		unsigned int UserFlags;                     // 28
		uint8_t unknown02c[0x4];
	};

	struct EntryDBBaseUtil
	{
		// src: PC_PDB_2019 0x141b6e100
		static bool ReleaseEntryAction(EntryBase* apEntry);
	};

	template <class TEntry>
	struct EntryQueue
	{
		BSNonReentrantSpinLock Lock;                // 00
		uint8_t unknown004[0x4];
		TEntry* pHead;                              // 08
		TEntry** ppTail;                            // 10

		void Push(TEntry* apEntry);
	};

	template <class TEntry>
	struct EntryBucketQueue
	{
		EntryQueue<TEntry> queues[32];              // 00
		unsigned int uiCurrentQueue;                // 300
	};

	template <class TTraits, class TDB>
	struct EntryDBTraits
	{
		struct CArgs;
	};

	template <class TEntry, class TDB>
	class RHandleType
	{
	public:
		RHandleType() : pEntry(0) {}
		~RHandleType();

		TEntry* GetPtr() const { return pEntry; }
		TEntry* operator->() const { return pEntry; }
		TEntry& operator*() const { return *pEntry; }

		TEntry* pEntry;  // 00
	};

	template <class TTraits>
	struct EntryDBBase
	{
		uint8_t unknown000[0x22700];
		EntryBucketQueue<Entry<BSAnimationDBData*, typename TTraits::CArgs> > ReleaseQueue;  // 22700

		void QueueRelease(Entry<BSAnimationDBData*, typename TTraits::CArgs>* apEntry)
		{
			// Q14: strip complete rotations by clearing the high bits with XOR to preserve the addition.
			const unsigned int next = ReleaseQueue.uiCurrentQueue + 31;
			const unsigned int uiIndex = next ^ (next & ~31u);
			ReleaseQueue.queues[uiIndex].Push(apEntry);
		}
	};

	template <class TTraits>
	class EntryDB : public EntryDBBase<EntryDBTraits<TTraits, EntryDB<TTraits> > >
	{
	};
}

namespace BShkbHkxDB
{
	struct DBTraits
	{
		class ArgsType
		{
		public:
			ArgsType(bool* apLoadedToken, const BSFixedString& arDBDataType) : pLoadedToken(apLoadedToken), DBDataType(arDBDataType)
			{
				if (pLoadedToken)
					*pLoadedToken = false;
			}
			~ArgsType() {}

			bool* pLoadedToken;          // 00
			BSFixedString DBDataType;    // 08
		};
	};

	typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs> AnimationDBEntry;
	typedef BSResource::RHandleType<AnimationDBEntry, BSResource::EntryDB<DBTraits> > AnimationDBHandle;

	// src: PC_PDB_2019 0x1414a6d10
	BSResource::ErrorCode Demand(const char* apPath, AnimationDBHandle& arHandle, bool abUnknown, const DBTraits::ArgsType& arArgs);
}

extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;  // the entry database singleton

namespace BSResource
{
	template <class TEntry, class TDB>
	RHandleType<TEntry, TDB>::~RHandleType()
	{
		TEntry* entry = pEntry;
		if (entry)
		{
			TDB* db = DAT_1438ccfd0;
			if (EntryDBBaseUtil::ReleaseEntryAction(entry))
				db->QueueRelease(entry);
		}
	}
}

namespace BShkbHkxDBUtils
{
	// src: PC_PDB_2019 0x1414a5c70
	const BSFixedString& QhkxDBDataName();
	// BShkbHkxDBUtils::QProjecthkxDBDataName (src: PDB 1.10.155): the shared map has no name at this address.
	const BSFixedString& BShkbHkxDBUtils_QProjecthkxDBDataName();
}

// src: PDB 1.10.155 (class BSAnimationDBData: virtual functions; the size, 0x8)
class BSAnimationDBData
{
public:
	virtual ~BSAnimationDBData();
	virtual const BSFixedString& GetDBDataTypeImpl() const = 0;
	virtual bool LoadImpl(const char* apPath, BSResource::BSTSmartPointer<BSResource::Stream, BSResource::BSTSmartPointerIntrusiveRefCount>& arStream) = 0;
};

// src: PDB 1.10.155 (class hkLoader: virtual functions; the size, 0x20)
class hkLoader
{
public:
	virtual ~hkLoader();
	virtual void __first_virtual_table_function__();
	virtual const hkClass* getClassType() const;
	virtual void deleteThisReferencedObject() const;
	virtual void* load(hkStreamReader* apReader, const hkClass& arClass, hkTypeInfoRegistry* apRegistry);
	virtual void* load(const char* apPath, const hkClass& arClass, hkTypeInfoRegistry* apRegistry);
	virtual void* load(hkStreamReader* apReader, const hkClass& arClass);
	virtual void* load(const char* apPath, const hkClass& arClass);
	virtual hkRootLevelContainer* load(hkStreamReader* apReader, hkTypeInfoRegistry* apRegistry);
	virtual hkRootLevelContainer* load(const char* apPath, hkTypeInfoRegistry* apRegistry);
	virtual hkRootLevelContainer* load(hkStreamReader* apReader);
	virtual hkRootLevelContainer* load(const char* apPath);

	uint8_t unknown008[0x18];
};

namespace BShkbHkxDB
{
	class ProjectDBData;

	// src: PDB 1.10.155 (class hkxDBData: bases at 0x0 and 0x20, member pContainer, QProjectData at slot 12; the size, 0x30)
	class hkxDBData : public hkLoader, public BSAnimationDBData
	{
	public:
		virtual ~hkxDBData();
		virtual ProjectDBData* QProjectData();

		hkRootLevelContainer* pContainer;  // 28
	};

	// src: PDB 1.10.155 (class ProjectDBData: member at 0x150)
	class ProjectDBData : public hkxDBData
	{
	public:
		uint8_t unknown030[0x120];
		void* unknown150;  // 150
	};
}

extern const hkClass hkbProjectDataClass_f;   // hkbProjectDataClass (src: PDB 1.10.155)
extern const hkClass hkaAnimationBindingClass_f;   // hkaAnimationBindingClass (src: PDB 1.10.155)
extern const hkClass hkaAnimationContainerClass_f;   // hkaAnimationContainerClass (src: PDB 1.10.155)
extern const hkClass hkRootLevelContainerClass_f;   // hkRootLevelContainerClass (src: PDB 1.10.155)

// src: PDB 1.10.155 (class hkaAnimationContainer: members at 0x30 and 0x38)
class hkaAnimationContainer
{
public:
	uint8_t unknown000[0x30];
	void** unknown030;  // 30
	int unknown038;     // 38
};

struct BSTArrayHeapAllocator;

template <class TMapValue, class TMapAllocator>
class BSTArray;

class hkbAssetLoader
{
public:
	virtual ~hkbAssetLoader();
	virtual void __first_virtual_table_function__();
	virtual const hkClass* getClassType() const;
	virtual void deleteThisReferencedObject() const;
	virtual void* loadAsset(const char* apRootPath, const char* apFilename, const hkClass& refClass) = 0;
	virtual void unloadAsset(const char* apRootPath, const char* apFilename) = 0;
	virtual void* loadAssetFromStream(const char* apRootPath, const char* apFilename, hkStreamReader* apStream, const hkClass& refClass) = 0;
	virtual void* loadUniqueAsset(const char* apRootPath, const char* apFilename, const hkClass& refClass);
	virtual void unloadUniqueAsset(const char* apRootPath, const char* apFilename, void* apAsset);

	uint8_t unknown008[0x8];
};

namespace
{
	// src: PDB 1.10.155 (class, bases, members, loadAsset and the other virtual functions; the size, 0x78)
	class BSResourceAssetLoader : public hkbAssetLoader
	{
	public:
		struct Entry
		{
			Entry* pNext;                                                     // 00
			BShkbHkxDB::AnimationDBHandle Handle;                             // 08
		};

	protected:
		bool AddHandle(BShkbHkxDB::AnimationDBHandle& arHandle);

	public:
		bool ReplicateLastLoadedHandle(BShkbHkxDB::AnimationDBHandle& arHandle) const;

		void* loadAsset(const char* apRootPath, const char* apFilename, const hkClass& refClass);

		uint8_t unknown010[0x48];
		Entry* pLastLoaded;                                                   // 58
		BShkbHkxDB::AnimationDBHandle ProjectHandle;                          // 60
		BSTArray<BShkbHkxDB::AnimationDBHandle, BSTArrayHeapAllocator>* pHandleA;  // 68
		bool bAttemptPopulateHandles;                                         // 70
		bool bLoadedToken;                                                    // 71
		bool bFoundLastFile;                                                  // 72
		uint8_t unknown073[0x5];
	};
}

void* BSResourceAssetLoader::loadAsset(const char* apRootPath, const char* apFilename, const hkClass& refClass)
{
	void* pResult;  // Q14: the merged result value, kept for the bytes (the PDB lists no such local)
	typedef BShkbHkxDB::DBTraits::ArgsType LoadArgs;
	// Q14: separate storage keeps the two requests in distinct stack slots.
	typedef std::aligned_storage<sizeof(LoadArgs), __alignof(LoadArgs)>::type ArgStorage;
	struct { ArgStorage binaryInput; ArgStorage textInput; } input;
	BSStaticStringT<260> sassetPath;
	BSStaticStringT<260> snormAssetPath;
	FilePathUtilities::Join(apRootPath, apFilename, sassetPath);
	if (!FilePathUtilities::NormPath(sassetPath.QString(), snormAssetPath, true))
		snormAssetPath.Set(sassetPath.QString(), 0);

	const bool bIsProjectData = refClass.getName() == hkbProjectDataClass_f.getName();
	BSResource::RHandleType<BShkbHkxDB::AnimationDBEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> > handle;
	const bool bIsAnimationBinding = refClass.getName() == hkaAnimationBindingClass_f.getName();

	if (snormAssetPath.QLength() > 0)
		snormAssetPath.SetChar(static_cast<unsigned __int64>(snormAssetPath.QLength()) - 1, 't');

	const BSFixedString& rDBDataType = bIsProjectData ? BShkbHkxDBUtils::BShkbHkxDBUtils_QProjecthkxDBDataName() : BShkbHkxDBUtils::QhkxDBDataName();
	BSResource::ErrorCode eError;
	{
		LoadArgs* args = new (&input.textInput) LoadArgs(&bLoadedToken, rDBDataType);
		eError = BShkbHkxDB::Demand(snormAssetPath.QString(), handle, false, *args);
		args->~LoadArgs();
	}
	if (eError != 0)
	{
		if (snormAssetPath.QLength() > 0)
		{
			snormAssetPath.SetChar(static_cast<unsigned __int64>(snormAssetPath.QLength()) - 1, 'x');
			LoadArgs* args = new (&input.binaryInput) LoadArgs(&bLoadedToken, rDBDataType);
			eError = BShkbHkxDB::Demand(snormAssetPath.QString(), handle, false, *args);
			args->~LoadArgs();
		}
	}

	hkRootLevelContainer* pContainer = eError ? 0 : (handle.GetPtr()->Data ? static_cast<BShkbHkxDB::hkxDBData*>(handle.GetPtr()->Data)->pContainer : 0);
	bFoundLastFile = pContainer != 0;
	if (pContainer)
	{
		AddHandle(handle);
		if (bIsProjectData)
		{
			BShkbHkxDB::ProjectDBData* pProjectData = static_cast<BShkbHkxDB::hkxDBData*>(pLastLoaded->Handle.GetPtr()->Data)->QProjectData();
			if (pProjectData)
			{
				ReplicateLastLoadedHandle(ProjectHandle);
				pResult = pProjectData->unknown150;
			}
			else
				pResult = 0;
		}
		else if (refClass.getName() == hkaAnimationBindingClass_f.getName())
		{
			hkaAnimationContainer* pAnimContainer = static_cast<hkaAnimationContainer*>(pContainer->findObjectByType(hkaAnimationContainerClass_f.getName(), 0));
			if (pAnimContainer && pAnimContainer->unknown038 > 0)
				pResult = pAnimContainer->unknown030[0];
			else
				pResult = 0;
		}
		else if (refClass.getName() == hkRootLevelContainerClass_f.getName())
		{
			pResult = pContainer;
		}
		else
		{
			pResult = pContainer->findObjectByType(refClass.getName(), 0);
		}
	}
	else
		pResult = 0;
	return pResult;
}
}   // namespace f4m_1417064b0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
