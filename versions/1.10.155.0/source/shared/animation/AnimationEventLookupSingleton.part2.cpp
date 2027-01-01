#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14002acc0
// ImportantEventData::ImportantEventData   animationeventlookupsingleton.cpp:87
namespace f4m_14002acc0 {
void BSFixedString_ctor(void*);
void BSTArrayBase_ctor(void*);

void* ImportantEventData_ctor(void* self)
{
    BSFixedString_ctor(self);
    *(uint32_t*)((char*)self + 8) = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    *(char*)((char*)self + 0x20) = 0;
    return self;
}
}   // namespace f4m_14002acc0

// @f4 0x14002ad00
// ImportantEventData::ImportantEventData   animationeventlookupsingleton.cpp:92
namespace f4m_14002ad00 {
void BSFixedString_ctor_2(void*);
void BSTArrayBase_ctor(void*);

void* ImportantEventData_ctor_2(void* self)
{
    BSFixedString_ctor_2(self);
    *(uint32_t*)((char*)self + 8) = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    *(char*)((char*)self + 0x20) = 0;
    return self;
}
}   // namespace f4m_14002ad00

// @f4 0x14002ad40
// ImportantEventData::ImportantEventData   animationeventlookupsingleton.cpp:97
namespace f4m_14002ad40 {
void BSFixedString_ctor_3(void*);
void BSTArray_ctor(void*, void*);

void* ImportantEventData_ctor_3(void* dst, void* src)
{
    BSFixedString_ctor_3(dst);
    BSTArray_ctor((char*)dst + 8, (char*)src + 8);
    *(char*)((char*)dst + 0x20) = *(char*)((char*)src + 0x20);
    return dst;
}
}   // namespace f4m_14002ad40

// @f4 0x14002ad80
// ImportantEventData::operator==   animationeventlookupsingleton.cpp:103
namespace f4m_14002ad80 {
// src: PC_PDB_2019 (class name).  Equal strings share one pool entry, so equality compares the entries.
class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

// src: PC_PDB_2019 (class name).  Reasoned layout: the items live in the object itself while the high bit of the
// capacity word is set, otherwise on the heap.
template <class T, unsigned int N>
class BSTSmallArray {
public:
    enum { LOCAL_STORAGE = 0x80000000 };

    unsigned int size() const { return uiSize; }

    const T& operator[](unsigned int auiIndex) const
    {
        return ((uiCapacity & LOCAL_STORAGE) ? kStorage.aLocal : kStorage.pHeap)[auiIndex];
    }

    unsigned int Find(const T& arItem) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xffffffff; ++i) {
            if (((uiCapacity & LOCAL_STORAGE) ? kStorage.aLocal : kStorage.pHeap)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    unsigned int uiCapacity;  // 00
    union Storage {
        T* pHeap;
        T aLocal[N];
    } kStorage;               // 08
    unsigned int uiSize;      // 10
};

// src: PC_PDB_2019 (class and member names, layout)
class ImportantEventData {
public:
    bool operator==(const ImportantEventData& arOther) const;

    BSFixedString EventName;                          // 00
    BSTSmallArray<BSFixedString, 1> ClipGeneratorNameA;  // 08
    bool bMotionDriven;                               // 20
};

// src: PC_PDB_2019 0x14002ad80
bool ImportantEventData::operator==(const ImportantEventData& arOther) const
{
    bool bEqual;
    if (EventName != arOther.EventName || ClipGeneratorNameA.size() != arOther.ClipGeneratorNameA.size() ||
        bMotionDriven != arOther.bMotionDriven) {
        bEqual = false;
    } else {
        bEqual = true;
        for (unsigned int i = 0; bEqual && i < ClipGeneratorNameA.size(); ++i)
            bEqual = arOther.ClipGeneratorNameA.Find(ClipGeneratorNameA[i]) != 0xffffffff;
    }
    return bEqual;
}
}   // namespace f4m_14002ad80

// @f4 0x14002ae60
// AnimationEventLookupSingleton::InitSDM   animationeventlookupsingleton.cpp:124
namespace f4m_14002ae60 {
extern void* DAT_1458cec20;
extern unsigned char DAT_1458cec30[];

void* BehaviorGraphSpecificDataLookupSingleton_ctor(void* source);

void AnimationEventLookupSingleton_InitSDM()
{
    if (DAT_1458cec20 == NULL)
    {
        DAT_1458cec20 = BehaviorGraphSpecificDataLookupSingleton_ctor(DAT_1458cec30);
    }
}
}   // namespace f4m_14002ae60

// @f4 0x14002ae90
// AnimationEventLookupSingleton::KillSDM   animationeventlookupsingleton.cpp:129
namespace f4m_14002ae90 {
extern void* DAT_1458cec20;

void AnimationEventLookupSingleton_KillSDM()
{
    void* p = DAT_1458cec20;
    if (p) {
        void** vt = *(void***)p;
        ((void (*)(void*, int))vt[0])(p, 0);
        DAT_1458cec20 = nullptr;
    }
}
}   // namespace f4m_14002ae90

// @f4 0x14002af10
// BehaviorNameRemappingSingleton::GetRemappedBehaviorName   animationeventlookupsingleton.cpp:196
namespace f4m_14002af10 {
namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString: a pooled string, compared by its entry)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;
    unsigned int QLength() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

namespace BSSubBehaviorUtils
{
    bool DoesBehaviorWrap(const char* apBehaviorName);
}

namespace
{
    // src: PC_PDB_2019 (the behavior graph data of one behavior: the name it is remapped to at 0x18; name assumed)
    struct BehaviorGraphSpecificData
    {
        char cData00[0x18];
        BSFixedString sRemappedName;   // 0x18
    };

    // src: PC_PDB_2019 (BSTHashMap<BSFixedString, BehaviorGraphSpecificData*>: the capacity at 0x0c, the end marker at
    // 0x18, the entries at 0x28)
    class BehaviorDataMap
    {
    public:
        struct Entry
        {
            BSFixedString kKey;                  // 0x00
            BehaviorGraphSpecificData* pValue;   // 0x08
            Entry* pNext;                        // 0x10
        };

        const Entry* Find(const BSFixedString& arKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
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
            return pFound;
        }

        bool GetAt(const BSFixedString& arKey, BehaviorGraphSpecificData*& arpValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
            const Entry* pEntry = Find(arKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                arpValue = pEntry->pValue;
            return bFound;
        }

        char cData00[0x0c];
        unsigned int uiCapacity;   // 0x0c
        char cData10[0x18 - 0x10];
        Entry* pEndMarker;         // 0x18
        char cData20[0x28 - 0x20];
        Entry* pEntries;           // 0x28
    };

    // src: PC_PDB_2019 (BehaviorGraphSpecificDataLookupSingleton: its data by behavior name at 0x18)
    class BehaviorGraphSpecificDataLookupSingleton
    {
    public:
        bool GetRemappedBehaviorName(BSFixedString& arName);

        char cData00[0x18];
        BehaviorDataMap kDataByName;   // 0x18
    };
}

extern BehaviorGraphSpecificDataLookupSingleton* DAT_1458cec20;   // the lookup singleton

namespace BehaviorNameRemappingSingleton
{
    bool GetRemappedBehaviorName(BSFixedString& arRootBehaviorName);
}

// Follows one remap of a wrapping behavior: true when the name was replaced by the next one in the chain.
inline bool FollowWrappedBehavior(BSFixedString& arName)
{
    BehaviorGraphSpecificDataLookupSingleton* pLookup = DAT_1458cec20;
    if (!BSSubBehaviorUtils::DoesBehaviorWrap(arName.QString()))
        return false;
    BehaviorGraphSpecificData* pData;
    if (!pLookup->kDataByName.GetAt(arName, pData) || !pData || !pData->sRemappedName.QLength())
        return false;
    arName = pData->sRemappedName;
    return true;
}

// Remaps a behavior name, then follows the remapped names of wrapping behaviors to the end of the chain.
// src: PC_PDB_2019 0x14002af10
bool BehaviorNameRemappingSingleton::GetRemappedBehaviorName(BSFixedString& arRootBehaviorName)
{
    const bool bRemapped = DAT_1458cec20->GetRemappedBehaviorName(arRootBehaviorName);
    while (bRemapped && FollowWrappedBehavior(arRootBehaviorName))
    {
    }
    return bRemapped;
}
}   // namespace f4m_14002af10

// @f4 0x14002b010
// IAnimationEventDataForEachFunctor::~IAnimationEventDataForEachFunctor   animationeventlookupsingleton.cpp:204
namespace f4m_14002b010 {
// Object whose vtable is installed here (src: RTTI IAnimationEventDataForEachFunctor).
struct IAnimationEventDataForEachFunctor {
    const void* const* vtable;
};

// vtable of IAnimationEventDataForEachFunctor (src: RTTI .?AVIAnimationEventDataForEachFunctor@@)
extern const void* const DAT_142c4b8e8[];

// src: RTTI (constructor of IAnimationEventDataForEachFunctor with nothing to do but install its vtable)
void ConstructIAnimationEventDataForEachFunctor(IAnimationEventDataForEachFunctor* object)
{
    object->vtable = DAT_142c4b8e8;
}
}   // namespace f4m_14002b010

// @f4 0x14002b030
// `anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton::BehaviorGraphSpecificDataLookupSingleton   animationeventlookupsingleton.cpp:209
namespace f4m_14002b030 {
struct Singleton_14002b030
{
    const void* unk00;                      
    const void* unk08;                      
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint32_t unk20;                         
    uint32_t unk24;                         
    uint32_t unk28;                         
    uint32_t unk2c;                         
    void* unk30;                            
    uint64_t unk38;                         
    void* unk40;                            
};

struct Probe_14002b030
{
    uint64_t unk00;                         
    uint64_t unk08;                         
};

struct EventManager_14002b030
{
    uint64_t unk00;                         
    uint64_t unk08;                         
    uint64_t eventSource;                   
};

struct EventList_14002b030
{
    uint64_t unk00;                         
    uint64_t unk08;                         
    uint64_t eventSource;                   
};

extern const void* const DAT_142c4b948[];
extern const void* const DAT_142c4b960[];
extern uint64_t DAT_1436ccfb8;
extern Singleton_14002b030* DAT_1458cec20;
extern EventManager_14002b030* DAT_1458cec18;
extern EventList_14002b030* DAT_1458cec78;
extern uint64_t DAT_1458cec90;
extern EventList_14002b030* DAT_1458cec80;
extern uint64_t DAT_1458ced00;

EventList_14002b030* BSTGlobalEvent_EventSource_ctor(uint64_t* eventId, uint64_t* eventSource);
EventList_14002b030* BSTGlobalEvent_EventSource_ctor_2(uint64_t* eventId, uint64_t* eventSource);
void BSTEventSource_RegisterSink(uint64_t* eventSource, Singleton_14002b030* sink);
void BSTEventSource_RegisterSink_2(uint64_t* eventSource, const void* sink);

Singleton_14002b030* BehaviorGraphSpecificDataLookupSingleton_ctor(Singleton_14002b030* singleton)
{
    Probe_14002b030* probe = reinterpret_cast<Probe_14002b030*>(&singleton->unk10);
    DAT_1458cec20 = probe ? reinterpret_cast<Singleton_14002b030*>(probe - 1) : nullptr;

    singleton->unk00 = DAT_142c4b948;
    (&singleton->unk08)[0] = DAT_142c4b960;
    singleton->unk24 = 0;
    singleton->unk28 = 0;
    singleton->unk2c = 0;
    singleton->unk40 = 0;
    singleton->unk30 = &DAT_1436ccfb8;

    EventList_14002b030* list = DAT_1458cec78;
    if (list == nullptr)
    {
        list = BSTGlobalEvent_EventSource_ctor(&DAT_1458cec90, &DAT_1458cec18->eventSource);
        DAT_1458cec78 = list;
    }
    BSTEventSource_RegisterSink(&list->eventSource, singleton);

    EventList_14002b030* list2 = DAT_1458cec80;
    if (list2 == nullptr)
    {
        list2 = BSTGlobalEvent_EventSource_ctor_2(&DAT_1458ced00, &DAT_1458cec18->eventSource);
        DAT_1458cec80 = list2;
    }
    BSTEventSource_RegisterSink_2(&list2->eventSource, &singleton->unk08);

    return singleton;
}
}   // namespace f4m_14002b030

// @f4 0x14002b290
// `anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton::ProcessEvent   animationeventlookupsingleton.cpp:223
namespace f4m_14002b290 {
extern "C" {
uint64_t AnimationSystemUtils_GetDirectoryFileID(void* self);
const uint32_t* BSResource_ID_ctor(void* storage, const char* path);
void BSResource_EntryDBBase_DirectoryForEachStream(void* registry, uint32_t pathId, void* context);
extern const char AnimationEventDataRootPathSC[];
extern uint8_t* DAT_1438ccfd0;
}

// src: Meshes/AnimTextData/AnimEventInfo/
int RegisterAnimEventInfo(void* self)
{
    struct {
        uint64_t pathStorage[2];
        uint64_t value;
        void* owner;
    } request;

    const uint64_t value = AnimationSystemUtils_GetDirectoryFileID(self);
    request.owner = self;
    request.value = value;
    const uint32_t* path = BSResource_ID_ctor(request.pathStorage, AnimationEventDataRootPathSC);
    BSResource_EntryDBBase_DirectoryForEachStream(DAT_1438ccfd0 + 0x100, path[2], &request.value);
    return 0;
}
}   // namespace f4m_14002b290

// @f4 0x14002b2f0
// `anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton::ProcessEvent   animationeventlookupsingleton.cpp:252
namespace f4m_14002b2f0 {
// src: PC_PDB_2019 0x14002b2f0

enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

struct AnimationDataCleanupEvent {};

template <class T>
class BSTEventSource;

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct ImportantEventData {};

extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);
extern "C" void BSTArray_DestructItems(void* arr, uint32_t start, uint32_t count);

extern "C" char DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* mgr, uint32_t* fence);
public:
    void Deallocate(void* ptr, bool aligned);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }
};

struct BehaviorSpecificData {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;
    BSFixedString name;
};

struct ScatterEntry {
    BSFixedString key;
    BehaviorSpecificData* value;
    ScatterEntry* next;
};

namespace {

class BehaviorGraphSpecificDataLookupSingleton {
public:
    virtual ~BehaviorGraphSpecificDataLookupSingleton();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent& ev, BSTEventSource<AnimationDataCleanupEvent>* source);

    uint8_t pad08[0x14];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    uint8_t pad28[0x10];
    ScatterEntry* pEntries;
};

BSEventNotifyControl BehaviorGraphSpecificDataLookupSingleton::ProcessEvent(
    const AnimationDataCleanupEvent& __formal,
    BSTEventSource<AnimationDataCleanupEvent>* source)
{
    if (pEntries) {
        uint32_t count = uiSize;
        if (count) {
            ScatterEntry* entry = pEntries;
            do {
                --count;
                if (entry->next) {
                    BehaviorSpecificData* val = entry->value;
                    if (val) {
                        val->name.~BSFixedString();
                        if (val->alloc.data) {
                            BSTArray_DestructItems(&val->alloc, 0, val->base.size);
                            val->alloc.Deallocate();
                            val->base.size = 0;
                        }
                        BSTArrayBase_dtor(&val->base);
                        BSTArrayHeapAllocator_dtor(&val->alloc);
                        MemoryManager::GetSingleton()->Deallocate(val, false);
                    }
                    entry->next = nullptr;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (count);
        }
    } else {
        uiSize = 0;
    }

    uint32_t cap = uiSize;
    uiFreeCount = cap;
    uiFreeOffset = cap;
    return kContinue;
}

} // namespace
}   // namespace f4m_14002b2f0

// @f4 0x14002b3f0
// `anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton::GetClipGeneratorForEvent   animationeventlookupsingleton.cpp:263
namespace f4m_14002b3f0 {
// Pooled string handle: BehaviorDataUtils_SetEventDataFindEventFunctorFunction compares two handles, BSFixedString_op_assign assigns one.
struct FixedString {
    const void* data;

    bool BehaviorDataUtils_SetEventDataFindEventFunctorFunction(const FixedString& other) const;
    FixedString& BSFixedString_op_assign(const FixedString& other);
};

void BSCRC32_GenerateCRC(uint32_t& crc, const void* key, uint32_t seed);

// Small array of strings that keeps one element inline; bit 31 of the capacity word marks inline storage.
struct StringSmallArray {
    uint32_t capacity;
    uint32_t unk04;
    union {
        FixedString* heap;
        FixedString local[1];
    };
    uint32_t size;
    uint32_t unk14;

    const FixedString* GetData() const { return (capacity & 0x80000000) ? local : heap; }
};

// A name and the strings stored under it.
struct NamedStrings {
    FixedString name;
    StringSmallArray values;
    uint64_t unk20;
};

struct NamedStringsArray {
    NamedStrings* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
};

// Scatter-table slot: key, value and the next slot of the chain.
struct Entry {
    FixedString key;
    NamedStringsArray* value;
    Entry* next;
};

// The engine's hash table keyed by string handles.
struct StringScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;

    Entry* GetEntry(uint32_t hash) const { return entries ? &entries[hash & (capacity - 1)] : 0; }

    // Looks key up; on success stores its value.
    bool Find(const FixedString& key, NamedStringsArray*& value) const {
        uint32_t crc;
        BSCRC32_GenerateCRC(crc, key.data, 0);
        Entry* found = 0;
        Entry* entry = GetEntry(crc);
        if (entry && entry->next) {
            do {
                if (entry->key.data == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        bool ok = found != 0;
        if (ok) value = found->value;
        return ok;
    }
};

struct StringTableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    StringScatterTable table;

    bool BehaviorGraphSpecificDataLookupSingleton_GetClipGeneratorForEvent(const FixedString& key, const FixedString& name, FixedString& out);
};

// Finds the list stored under key, then the entry called name in it, and copies that entry's first string to out.
bool StringTableOwner::BehaviorGraphSpecificDataLookupSingleton_GetClipGeneratorForEvent(const FixedString& key, const FixedString& name, FixedString& out) {
    NamedStringsArray* list;
    if (!table.Find(key, list) || !list) return false;
    uint32_t count = list->size;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        NamedStrings* items = list->data;
        if (items[i].name.BehaviorDataUtils_SetEventDataFindEventFunctorFunction(name)) index = i;
    }
    if (index != 0xFFFFFFFF) {
        NamedStrings& named = list->data[index];
        if (named.values.size != 0) {
            out.BSFixedString_op_assign(*named.values.GetData());
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14002b3f0

// @f4 0x14002b530
// `anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton::ForEachImportantEventData   animationeventlookupsingleton.cpp:282
namespace f4m_14002b530 {
// src: PC_PDB_2019 0x14002b530

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedString
{
public:
    void* pData;
};

namespace BSContainer
{
    enum ForEachResult { kContinue = 0, kStop = 1 };
}

struct ImportantEventData;

class IAnimationEventDataForEachFunctor
{
public:
    virtual ~IAnimationEventDataForEachFunctor();
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor);
};

template <class V>
struct FixedStringTable
{
    struct Entry
    {
        BSFixedString Key;
        V Value;
        Entry* pNext;
    };

    __forceinline const Entry* Find(const BSFixedString& arName) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        const Entry* pFound = 0;
        if (!pEntries) {
            return pFound;
        }
        {
            const Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const BSFixedString& arName, V& arValue) const
    {
        const Entry* pEntry = Find(arName);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    char pad00[0x4];
    unsigned int uiCapacity;   // +0x04
    char pad08[0x8];
    Entry* pSentinel;          // +0x10
    char pad18[0x8];
    Entry* pEntries;           // +0x20
};

template <class V>
struct FixedStringMap
{
    void* pPad00;
    FixedStringTable<V> kTable;   // +0x08
};

namespace
{
    class BehaviorGraphSpecificDataLookupSingleton
    {
    public:
        typedef BSTArray<ImportantEventData, BSTArrayHeapAllocator> EventDataArray;

        bool ForEachImportantEventData(const BSFixedString& arRootBehaviorName, IAnimationEventDataForEachFunctor& arFunctor);

        char pad00[0x18];
        FixedStringMap<EventDataArray*> ImportantEventMap;   // +0x18
    };
}

bool BehaviorGraphSpecificDataLookupSingleton::ForEachImportantEventData(const BSFixedString& arRootBehaviorName, IAnimationEventDataForEachFunctor& arFunctor)
{
    EventDataArray* pArray;
    if (ImportantEventMap.kTable.GetAt(arRootBehaviorName, pArray) && pArray) {
        pArray->ForEach(arFunctor);
        return true;
    }
    return false;
}
}   // namespace f4m_14002b530

// @f4 0x14002b5f0
// `anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton::GetRemappedBehaviorName   animationeventlookupsingleton.cpp:295
namespace f4m_14002b5f0 {
namespace BSStringPool
{
    struct Entry;
}

class BSFixedString
{
public:
    const char* QString() const;
    unsigned int QLength() const;
    BSFixedString& operator=(const BSFixedString& arRHS);
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    BSStringPool::Entry* pData;
};

namespace BSSubBehaviorUtils
{
    bool DoesBehaviorWrap(const char* apBehaviorName);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& ruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BehaviorSpecificData
{
    void* pUnk00;
    void* pUnk08;
    void* pUnk10;
    BSFixedString kRemappedBehaviorName;
};

struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiHash;
    }
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAt(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(arKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                key_type kTarget = arKey;
                do
                {
                    if (pEntry->kKey == kTarget)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->kValue;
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

typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BehaviorSpecificData*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BehaviorSpecificData*, BSTScatterTableDefaultKVStorage> >, 8> > BehaviorMap;

namespace
{
    class BehaviorGraphSpecificDataLookupSingleton
    {
    public:
        bool GetRemappedBehaviorName(BSFixedString& arBehaviorName);

        void* pUnk00;
        void* pUnk08;
        void* pUnk10;
        void* pUnk18;
        BehaviorMap kBehaviorMap;
    };

    // src: PC_PDB_2019 0x14002b5f0
    bool BehaviorGraphSpecificDataLookupSingleton::GetRemappedBehaviorName(BSFixedString& arBehaviorName)
    {
        if (BSSubBehaviorUtils::DoesBehaviorWrap(arBehaviorName.QString()))
        {
            BehaviorSpecificData* pData;
            if (kBehaviorMap.GetAt(arBehaviorName, pData) && pData && pData->kRemappedBehaviorName.QLength() > 0)
            {
                arBehaviorName = pData->kRemappedBehaviorName;
                return true;
            }
        }
        return false;
    }
}
}   // namespace f4m_14002b5f0

// @f4 0x14002ba10
// <lambda_cffafe94d216b27e610eb2f558057bc4>::operator()   animationeventlookupsingleton.cpp:227
namespace f4m_14002ba10 {
struct IDPair
{
    uint32_t file; // +0
    uint32_t ext;  // +4
};

struct StreamRef
{
    void* ptr;     // +0
};

struct GraphData
{
    uint8_t alloc[0x10];  // +0
    uint8_t base[0x8];    // +0x10
    uint8_t wrapped[0x8]; // +0x18
};

struct ResultHolder
{
    uint8_t* volatile ptr; // +0
};

struct RefObj
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    uint8_t pad[4];        // +8
    volatile long flags;   // +0xc
};

struct Lambda
{
    IDPair* id;    // +0
    void* table;   // +8

    int lambda_cffafe94_op_call(IDPair* fileID, StreamRef* stream) const;
};

extern "C"
{
    extern int DAT_1438cce00;
    extern unsigned char DAT_1438cc980[];

    bool ReadInformationForBehaviorHelper(void*, void*, void*);
    bool BSTScatterTableKernel_SetAt(void*, void*, uint32_t, void*, void*, void*);
    void BSTArray_DestructItems(void*, uint32_t, uint32_t);
    void BSTScatterTableBase_Rehash(void*);
    void BSResourceNiBinaryStream_ctor(void*, void*, uint8_t, uint8_t);
    void MemoryManager_UpdateInitState(void*, void*);
    void* MemoryManager_Allocate(void*, int, int, int);
    void BSCRC32_GenerateCRC(void*, void*, uint32_t);
    void BSTArrayBase_ctor(void*);
    void BSTArrayBase_dtor(void*);
    void BSTArrayHeapAllocator_ctor(void*);
    void BSTArrayHeapAllocator_Deallocate(void*);
    void BSTArrayHeapAllocator_dtor(void*);
    void BSFixedString_ctor(void*);
    void BSFixedString_ctor_4(void*, void*);
    void BSFixedString_dtor(void*);
    void BSResourceNiBinaryStream_dtor(void*);
}

int Lambda::lambda_cffafe94_op_call(IDPair* fileID, StreamRef* stream) const
{
    uint64_t key1 = ((uint64_t)fileID->ext << 0x20) | fileID->file;
    IDPair* idp = id;
    uint64_t key2 = ((uint64_t)idp->ext << 0x20) | idp->file;
    if (key1 == key2)
    {
        return 1;
    }
    bool readAll = true;

    uint8_t behaviorName[0x8];
    uint8_t SetStream[0x30];
    GraphData graphData;

    BSResourceNiBinaryStream_ctor(SetStream, stream, readAll, readAll);
    BSTArrayHeapAllocator_ctor(graphData.alloc);
    BSTArrayBase_ctor(graphData.base);
    BSFixedString_ctor(graphData.wrapped);
    BSFixedString_ctor(behaviorName);
    if (ReadInformationForBehaviorHelper(SetStream, behaviorName, graphData.alloc))
    {
        uint8_t temp;
        uint32_t crc;
        ResultHolder holder;
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        uint8_t* p = (uint8_t*)MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, 0);
        if (p != 0)
        {
            BSTArrayHeapAllocator_ctor(p);
            BSTArrayBase_ctor(p + 0x10);
            BSFixedString_ctor_4(p + 0x18, graphData.wrapped);
            uint32_t a = *(uint32_t*)(p + 0x10);
            uint32_t b = *(uint32_t*)graphData.base;
            ((uint32_t*)graphData.base)[0] = a;
            ((uint32_t*)(p + 0x10))[0] = b;
            uint32_t c = *(uint32_t*)(p + 8);
            uint32_t d = *(uint32_t*)(graphData.alloc + 8);
            ((uint32_t*)(graphData.alloc + 8))[0] = c;
            holder.ptr = p;
            ((uint32_t*)(p + 8))[0] = d;
            void* e = *(void**)p;
            void* f = *(void**)graphData.alloc;
            ((void**)graphData.alloc)[0] = e;
            ((void**)p)[0] = f;
        }
        else
        {
            holder.ptr = 0;
        }
        uint8_t* tbl = (uint8_t*)table + 0x20;
        BSCRC32_GenerateCRC(&crc, *(void**)behaviorName, 0);
        uint32_t crcVal = crc;
        while (!BSTScatterTableKernel_SetAt(tbl, *(void**)(tbl + 0x20), crcVal, behaviorName, (void*)&holder.ptr, &temp))
        {
            BSTScatterTableBase_Rehash(tbl);
        }
    }
    RefObj* ref = *(RefObj**)stream;
    long oldFlags;
    do
    {
        oldFlags = ref->flags;
    }
    while (_InterlockedCompareExchange(&ref->flags, oldFlags & 0xfffffff1, oldFlags) != oldFlags);
    ref->vf2();
    BSFixedString_dtor(behaviorName);
    BSFixedString_dtor(graphData.wrapped);
    if (*(void**)graphData.alloc != 0)
    {
        BSTArray_DestructItems(graphData.alloc, 0, *(uint32_t*)graphData.base);
        BSTArrayHeapAllocator_Deallocate(graphData.alloc);
        *(uint32_t*)graphData.base = 0;
    }
    BSTArrayBase_dtor(graphData.base);
    BSTArrayHeapAllocator_dtor(graphData.alloc);
    BSResourceNiBinaryStream_dtor(SetStream);
    return 1;
}
}   // namespace f4m_14002ba10

// @f4 0x14002bda0
// BSTArray<ImportantEventData,BSTArrayHeapAllocator>::Add<BSFixedString const &>   bstarray.inl:629
namespace f4m_14002bda0 {
struct Item_bda0 { char data[0x28]; };
struct Outer_bda0 {
    Item_bda0* data;
    uint32_t count;
    uint32_t pad;
    BSTArrayBase array;
};

extern "C" void* BSFixedString_QString(void*);
extern "C" void BSFixedString_ctor_2(void*, void*);
extern "C" void BSTArrayBase_ctor(void*);

uint32_t BSTArray_Add(Outer_bda0* self, void* src)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 0x28);
    f.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xFFFFFFFFu) {
        Item_bda0* slot = &self->data[idx];
        if (slot) {
            void* p = BSFixedString_QString(src);
            BSFixedString_ctor_2(slot, p);
            *(uint32_t*)((char*)slot + 8) = 0x80000000;
            BSTArrayBase_ctor((char*)slot + 0x18);
            *(uint8_t*)((char*)slot + 0x20) = 0;
        }
    }
    return idx;
}
}   // namespace f4m_14002bda0

// @f4 0x14002bfc0
// BSTArray<ImportantEventData,BSTArrayHeapAllocator>::ConstructItems<BSFixedString const &>   bstarray.inl:1352
namespace f4m_14002bfc0 {
const char* BSFixedString_QString(const void* str) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

enum { SMALL_ARRAY_INLINE = 0x80000000 };

struct Entry_14002bfc0
{
    BSFixedString name;             // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    char storage[8];                // 0x10
    BSTArrayBase base;              // 0x18
    uint32_t pad1c;
    uint8_t flag;                   // 0x20
    char pad21[7];

    Entry_14002bfc0(const char* text) throw() : name(text), capacity(SMALL_ARRAY_INLINE)
    {
        BSTArrayBase_ctor(&base);
        flag = 0;
    }
};

struct EntryArray_14002bfc0
{
    Entry_14002bfc0* data;

    void BSTArray_ConstructItems(uint32_t index, uint32_t count, const void* name);
};

void EntryArray_14002bfc0::BSTArray_ConstructItems(uint32_t index, uint32_t count, const void* name)
{
    Entry_14002bfc0* entry = &data[index];
    for (uint32_t i = 0; i < count; ++i, ++entry)
        new (entry) Entry_14002bfc0(BSFixedString_QString(name));
}
}   // namespace f4m_14002bfc0

// @f4 0x14002c110
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::DirectoryForEachStream<<lambda_cffafe94d216b27e610eb2f558057bc4> >   bsresourceentrydb.h:1029
namespace f4m_14002c110 {
// Two-part identifier.
struct EntryId
{
    EntryId* BSResource_FileID_ctor(uint32_t first, uint32_t second);  // sets both parts, returns this

    uint32_t unk00;
    uint32_t unk04;
};

// Database key: an identifier plus the type the entry is filed under.
struct EntryKey
{
    EntryKey()
    {
        id.unk00 = 0;
        id.unk04 = 0;
        type = 0;
    }
    explicit EntryKey(uint32_t entryType)
    {
        id.BSResource_FileID_ctor(0, 0);
        type = entryType;
    }

    EntryId  id;    // 00
    uint32_t type;  // 08
};

// Shared entry; the upper 20 bits of the word at 0C count references.
struct SharedEntry
{
    virtual ~SharedEntry();

    // Drops one reference and deletes the entry when none are left.
    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            delete this;
        }
    }

    uint32_t      unk08;
    volatile long refCountAndFlags;  // 0C
};

struct EntryDatabase
{
    void BSResource_SDirectory2_Goto(const EntryKey* start);                   // positions the cursor at start
    bool BSResource_SDirectory2_Next(EntryKey* key, SharedEntry** entry);    // next entry, false at the end
    void SDirectory2_HandlePolicy_ReleaseReader();                                        // releases the database
};

void BSResource_SDirectory2_GetReader(EntryDatabase** database);  // acquires the database

struct EntryCollector
{
    void lambda_cffafe94_op_call(EntryKey* key, SharedEntry** entry);
};

struct EntryTypeQuery
{
    uint32_t BSResource_EntryDBBase_DirectoryForEachStream(uint32_t type, EntryCollector* collector);
};

// Hands every database entry of the given type to the collector; returns 1 when there were none, else 0.
uint32_t EntryTypeQuery::BSResource_EntryDBBase_DirectoryForEachStream(uint32_t type, EntryCollector* collector)
{
    EntryKey key;
    SharedEntry* entry = 0;
    EntryDatabase* database;
    BSResource_SDirectory2_GetReader(&database);

    uint32_t none = 1;
    EntryKey start(type);
    database->BSResource_SDirectory2_Goto(&start);
    while (database->BSResource_SDirectory2_Next(&key, &entry) && key.type == type) {
        collector->lambda_cffafe94_op_call(&key, &entry);
        none = 0;
    }
    database->SDirectory2_HandlePolicy_ReleaseReader();
    if (entry) {
        entry->DecRef();
    }
    return none;
}
}   // namespace f4m_14002c110

// @f4 0x14002d5c0
// `anonymous namespace'::BehaviorGraphSpecificData::BehaviorGraphSpecificData   animationeventlookupsingleton.cpp:41
namespace f4m_14002d5c0 {
struct Extra_14002d5c0
{
    uint64_t unk00;                      
};

struct SwapArray_14002d5c0
{
    BSTArrayHeapAllocator allocator;     
    BSTArrayBase count;                  
    Extra_14002d5c0 extra;               
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
void BSFixedString_ctor_4(Extra_14002d5c0* a, Extra_14002d5c0* b);

static inline void swapUint32_14002d5c0(uint32_t& a, uint32_t& b)
{
    uint32_t t = a;
    a = b;
    b = t;
}

static inline void swapPointer_14002d5c0(void*& a, void*& b)
{
    void* t = a;
    a = b;
    b = t;
}

SwapArray_14002d5c0* BehaviorGraphSpecificData_ctor(SwapArray_14002d5c0* first, SwapArray_14002d5c0* second)
{
    BSTArrayHeapAllocator_ctor(&first->allocator);
    BSTArrayBase_ctor(&first->count);
    BSFixedString_ctor_4(&first->extra, &second->extra);

    swapUint32_14002d5c0(second->count.size, first->count.size);
    swapUint32_14002d5c0(second->allocator.capacity, first->allocator.capacity);
    swapPointer_14002d5c0(second->allocator.data, first->allocator.data);

    return first;
}
}   // namespace f4m_14002d5c0

// @f4 0x14002d630
// `anonymous namespace'::BehaviorGraphSpecificData::BehaviorGraphSpecificData   animationeventlookupsingleton.cpp:34
namespace f4m_14002d630 {
struct S { char pad[0x10]; void* f10; void* f18; };
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSFixedString_ctor(void*);
S* BehaviorGraphSpecificData_ctor_2(S* self) { BSTArrayHeapAllocator_ctor(self); BSTArrayBase_ctor(&self->f10); BSFixedString_ctor(&self->f18); return self; }
}   // namespace f4m_14002d630

// @f4 0x14002e1b0
// `anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton::`scalar deleting destructor'
namespace f4m_14002e1b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BehaviorGraphSpecificDataLookupSingleton_dtor(void* object);

void* BehaviorGraphSpecificDataLookupSingleton_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BehaviorGraphSpecificDataLookupSingleton_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14002e1b0

// @f4 0x14002e210
// IAnimationEventDataForEachFunctor::`scalar deleting destructor'
#pragma push_macro("IAnimationEventDataForEachFunctor_DESTRUCTOR_DECLARED")
namespace f4m_14002e210 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IAnimationEventDataForEachFunctor_DESTRUCTOR_DECLARED
#define IAnimationEventDataForEachFunctor_DESTRUCTOR_DECLARED
class IAnimationEventDataForEachFunctor {
public:
    virtual ~IAnimationEventDataForEachFunctor() {}
};
#endif

IAnimationEventDataForEachFunctor* IAnimationEventDataForEachFunctor_scalar_deleting_destructor(IAnimationEventDataForEachFunctor* object, unsigned int flags)
{
    object->IAnimationEventDataForEachFunctor::~IAnimationEventDataForEachFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14002e210
#pragma pop_macro("IAnimationEventDataForEachFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14002e650
// BSstrempty   bsstring.h:350
namespace f4m_14002e650 {
// True when the string is missing or empty.
bool BSstrempty(const char* text)
{
    if (text == NULL || *text == 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_14002e650
