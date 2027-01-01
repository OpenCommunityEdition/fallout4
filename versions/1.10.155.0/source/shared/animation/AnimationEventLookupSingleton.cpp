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

// @f4 0x14002ae50
// BehaviorDataUtils::SetEventDataFindEventFunctorFunction   animationeventlookupsingleton.cpp:119
namespace f4m_14002ae50 {
class NiObject {
public:
    bool BehaviorDataUtils_SetEventDataFindEventFunctorFunction(const NiObject* other);

    void* vtable;
};

bool NiObject::BehaviorDataUtils_SetEventDataFindEventFunctorFunction(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_14002ae50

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

// @f4 0x14002aec0
// AnimationEventLookupSingleton::GetClipGeneratorForEvent   animationeventlookupsingleton.cpp:138
namespace f4m_14002aec0 {
extern void* DAT_1458cec20;
void BehaviorGraphSpecificDataLookupSingleton_GetClipGeneratorForEvent(void*, void*, void*, void*);

void AnimationEventLookupSingleton_GetClipGeneratorForEvent(void* apArg1, void* apArg2, void* apArg3)
{
    BehaviorGraphSpecificDataLookupSingleton_GetClipGeneratorForEvent(DAT_1458cec20, apArg1, apArg2, apArg3);
}
}   // namespace f4m_14002aec0

// @f4 0x14002aee0
// AnimationEventLookupSingleton::ForEachImportantEventData   animationeventlookupsingleton.cpp:146
namespace f4m_14002aee0 {
extern void* DAT_1458cec20;
void BehaviorGraphSpecificDataLookupSingleton_ForEachImportantEventData(void*, void*, void*);

void AnimationEventLookupSingleton_ForEachImportantEventData(void* apArg1, void* apArg2)
{
    BehaviorGraphSpecificDataLookupSingleton_ForEachImportantEventData(DAT_1458cec20, apArg1, apArg2);
}
}   // namespace f4m_14002aee0

// @f4 0x14002af00
// AnimationEventLookupSingleton::GetDataRelativePathForFiles   animationeventlookupsingleton.cpp:153
namespace f4m_14002af00 {
// src: the AnimEventInfoDirectory string literal returned by this getter.
const char* GetAnimEventInfoDirectory()
{
    return "Meshes/AnimTextData/AnimEventInfo/";
}
}   // namespace f4m_14002af00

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

// @f4 0x14002bc60
// <lambda_5e1f0cd938f9ecb5346bcb65b340f3c9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14002bc60 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5e1f0cd9_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14002bc60

// @f4 0x14002bcf0
// <lambda_aa0eab465b626df47dad9bb9ceb49a97>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14002bcf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_aa0eab46_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14002bcf0

// @f4 0x14002bd40
// <lambda_aa0eab465b626df47dad9bb9ceb49a97>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14002bd40 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry;
struct AssetManager
{
    uint8_t managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&manager->registry, asset);
        (void)asset->referenceState;
    }
}

bool lambda_aa0eab46(Asset* const& entry)
{
    NotifyChangedAsset(entry, DAT_1438ccfd0);
    return true;
}
}   // namespace f4m_14002bd40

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

// @f4 0x14002be40
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::Add<char *>   bstarray.inl:629
namespace f4m_14002be40 {
template<int N> class BSTSmallArrayHeapAllocator {};

struct Outer_be40 {
    uint32_t flags;
    char pad[0xc];
    BSTArrayBase array;
};

extern "C" void BSFixedString_ctor_2(void*, void*);

uint32_t BSTArray_Add_2(Outer_be40* self, void* src)
{
    uint32_t count = self->flags & 0x7fffffffu;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > f((BSTSmallArrayHeapAllocator<8>*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 8);
    f.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xFFFFFFFFu) {
        uint64_t* data = (self->flags & 0x80000000u)
            ? (uint64_t*)((char*)self + 8)
            : *(uint64_t**)((char*)self + 8);
        uint64_t* slot = &data[idx];
        if (slot)
            BSFixedString_ctor_2(slot, src);
    }
    return idx;
}
}   // namespace f4m_14002be40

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

// @f4 0x14002c030
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::ConstructItems<BSFixedString const &>   bstarray.inl:1352
namespace f4m_14002c030 {
void BSFixedString_ctor_3(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems_2(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor_3(current, argument);
        ++current;
    }
}
}   // namespace f4m_14002c030

// @f4 0x14002c090
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::ConstructItems<char *>   bstarray.inl:1352
namespace f4m_14002c090 {
struct Outer_c090 { uint32_t flags; char pad[0xc]; };
extern "C" void BSFixedString_ctor_2(void*, void*);
void BSTArray_ConstructItems_3(Outer_c090* self, uint32_t start, uint32_t count, void* src)
{
    uint64_t* data = (self->flags & 0x80000000u)
        ? (uint64_t*)((char*)self + 8)
        : *(uint64_t**)((char*)self + 8);
    uint64_t* dst = data + start;
    if (!count) return;
    uint64_t n = count;
    do {
        if (dst) BSFixedString_ctor_2(dst, src);
        dst++;
    } while (--n);
}
}   // namespace f4m_14002c090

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

// @f4 0x14002c210
// Find<BSTEventSink<AnimationDataCleanupEvent> *,ArrayEqualFunctor<BSTEventSink<AnimationDataCleanupEvent> *,BSTEventSink<AnimationDataCleanupEvent> *>,BSTArrayHeapAllocator,BSTEventSink<AnimationDataCl   bstarrayalg.h:197
namespace f4m_14002c210 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_f(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.
int32_t BSTPointerArray::Find_f(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14002c210

// @f4 0x14002c260
// Find<BSTEventSink<AnimationDataCleanupEvent> *,BSTArrayHeapAllocator,BSTEventSink<AnimationDataCleanupEvent> *>   bstarrayalg.h:220
namespace f4m_14002c260 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkAnimationDataCleanupEventPtrArray& array, BSTEventSinkAnimationDataCleanupEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAnimationDataCleanupEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14002c260

// @f4 0x14002c2b0
// Find<BSTEventSink<AnimationDataSetupEvent> *,ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent> *,BSTEventSink<AnimationDataSetupEvent> *>,BSTArrayHeapAllocator,BSTEventSink<AnimationDataSetupEve   bstarrayalg.h:197
namespace f4m_14002c2b0 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent>*, BSTEventSink<AnimationDataSetupEvent>*>: tells whether two items are the same.
struct BSTEventSinkAnimationDataSetupEventEqualFunctor {
    bool operator()(const BSTEventSinkAnimationDataSetupEvent* a, const BSTEventSinkAnimationDataSetupEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_3(BSTEventSinkAnimationDataSetupEventPtrArray& array, BSTEventSinkAnimationDataSetupEvent*& key, uint32_t start, BSTEventSinkAnimationDataSetupEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAnimationDataSetupEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14002c2b0

// @f4 0x14002c300
// Find<BSTEventSink<AnimationDataSetupEvent> *,BSTArrayHeapAllocator,BSTEventSink<AnimationDataSetupEvent> *>   bstarrayalg.h:220
namespace f4m_14002c300 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_4(BSTEventSinkAnimationDataSetupEventPtrArray& array, BSTEventSinkAnimationDataSetupEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAnimationDataSetupEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14002c300

// @f4 0x14002c350
// Find<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSTGlo   bstarrayalg.h:197
namespace f4m_14002c350 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTEventSink<BSTGlobalEvent::KillSDMEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSTGlobalEvent_KillSDMEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTGlobalEvent_KillSDMEvent* a, const BSTEventSinkBSTGlobalEvent_KillSDMEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_5(BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray& array, BSTEventSinkBSTGlobalEvent_KillSDMEvent*& key, uint32_t start, BSTEventSinkBSTGlobalEvent_KillSDMEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14002c350

// @f4 0x14002c3a0
// Find<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>   bstarrayalg.h:220
namespace f4m_14002c3a0 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_6(BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray& array, BSTEventSinkBSTGlobalEvent_KillSDMEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14002c3a0

// @f4 0x14002c3f0
// Find<ImportantEventData,bool __cdecl(ImportantEventData const &,BSFixedString const &),BSTArrayHeapAllocator,BSFixedString>   bstarrayalg.h:197
namespace f4m_14002c3f0 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSFixedString { const char* data; };

template<class T, unsigned Count>
class BSTSmallArray {
    unsigned capacity;
    union {
        T* heap;
        unsigned char local[sizeof(T) * Count];
    };
    BSTArrayBase elements;
};

struct ImportantEventData {
    BSFixedString EventName;
    BSTSmallArray<BSFixedString, 1> ClipGeneratorNameA;
    bool bMotionDriven;
};

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x14002c3f0
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool EventPredicate(const ImportantEventData&, const BSFixedString&);
template unsigned Find<ImportantEventData, EventPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const BSTArray<ImportantEventData, BSTArrayHeapAllocator>&, const BSFixedString&, unsigned, EventPredicate&);
}   // namespace f4m_14002c3f0

// @f4 0x14002c460
// Find<BSFixedString,ArrayEqualFunctor<BSFixedString,BSFixedString>,BSTSmallArrayHeapAllocator<8>,BSFixedString>   bstarrayalg.h:197
namespace f4m_14002c460 {
struct PointerArray
{
    uint32_t capacity;
    union
    {
        uint64_t inlineItem;
        const uint64_t* heapItems;
    } storage;
    uint32_t size;
};

uint32_t Find_7(const PointerArray* array, const uint64_t* item, uint32_t index)
{
    const uint32_t size = array->size;
    uint32_t result = UINT32_MAX;

    for (; index < size && result == UINT32_MAX; ++index)
    {
        const uint64_t* items = (array->capacity & 0x80000000u)
            ? &array->storage.inlineItem
            : array->storage.heapItems;
        if (items[index] == *item)
            result = index;
    }

    return result;
}
}   // namespace f4m_14002c460

// @f4 0x14002c4c0
// BSTArray<ImportantEventData,BSTArrayHeapAllocator>::ForEach<IAnimationEventDataForEachFunctor>   bstarray.h:676
namespace f4m_14002c4c0 {
struct ProcedureEntry;

enum ProcedureVisitResult : uint32_t
{
    ContinueTraversal = 1
};

struct ProcedureVisitor
{
    virtual ~ProcedureVisitor();
    virtual ProcedureVisitResult Visit(ProcedureEntry* entry) = 0;
};

struct ProcedureEntries
{
    unsigned char* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    static const size_t entrySize = 0x28;

    unsigned char* At(uint32_t index) const
    {
        unsigned char* entry = 0;
        if (count)
            entry = entries + static_cast<size_t>(index) * entrySize;
        return entry;
    }
};

ProcedureVisitResult BSTArray_ForEach(const ProcedureEntries* procedures, ProcedureVisitor* visitor)
{
    unsigned char* current = procedures->At(0);
    unsigned char* end = procedures->At(procedures->count);
    ProcedureVisitResult result = ContinueTraversal;
    for (; current != end; current += ProcedureEntries::entrySize)
    {
        result = visitor->Visit(reinterpret_cast<ProcedureEntry*>(current));
        if (result != ContinueTraversal)
            break;
    }
    return result;
}
}   // namespace f4m_14002c4c0

// @f4 0x14002c540
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterT   bstscattertable.h:342
namespace f4m_14002c540 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_14002c540

// @f4 0x14002c5c0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_14002c5c0 {
extern void* DAT_1458cec80;
extern unsigned char DAT_1458ced00[];

void* BSTGlobalEvent_EventSource_ctor_2(unsigned char* source, void* object);

void BSTSingletonSDM_InitSDM(void* object)
{
    if (DAT_1458cec80 == NULL)
    {
        DAT_1458cec80 = BSTGlobalEvent_EventSource_ctor_2(DAT_1458ced00, object);
    }
}
}   // namespace f4m_14002c5c0

// @f4 0x14002c5f0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_14002c5f0 {
extern unsigned char DAT_1458cec90[];
extern void* DAT_1458cec78;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* first)
{
    if (DAT_1458cec78 == 0)
    {
        DAT_1458cec78 = BSTGlobalEvent_EventSource_ctor(DAT_1458cec90, first);
    }
}
}   // namespace f4m_14002c5f0

// @f4 0x14002c620
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent> > > >::InitSDM<BSTGlobalEve   bstsingleton.h:111
namespace f4m_14002c620 {
extern unsigned char DAT_1458ced00[];
extern void* DAT_1458cec80;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_1458cec80 == 0)
    {
        DAT_1458cec80 = BSTGlobalEvent_EventSource_ctor_2(DAT_1458ced00, apArg1);
    }
}
}   // namespace f4m_14002c620

// @f4 0x14002c650
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent> > > >::InitSDM<BSTGlobalEvent::   bstsingleton.h:111
namespace f4m_14002c650 {
extern unsigned char DAT_1458cec90[];
extern void* DAT_1458cec78;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_2(void* apArg1)
{
    if (DAT_1458cec78 == 0)
    {
        DAT_1458cec78 = BSTGlobalEvent_EventSource_ctor(DAT_1458cec90, apArg1);
    }
}
}   // namespace f4m_14002c650

// @f4 0x14002c680
// IsInArray<BSTEventSink<AnimationDataCleanupEvent> *,ArrayEqualFunctor<BSTEventSink<AnimationDataCleanupEvent> *,BSTEventSink<AnimationDataCleanupEvent> *>,BSTArrayHeapAllocator,BSTEventSink<AnimationD   bstarrayalg.h:305
namespace f4m_14002c680 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AnimationDataCleanupEvent>*, BSTEventSink<AnimationDataCleanupEvent>*>: tells whether two items are the same.
struct BSTEventSinkAnimationDataCleanupEventEqualFunctor {
    bool operator()(const BSTEventSinkAnimationDataCleanupEvent* a, const BSTEventSinkAnimationDataCleanupEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkAnimationDataCleanupEventPtrArray& array, BSTEventSinkAnimationDataCleanupEvent*& key, BSTEventSinkAnimationDataCleanupEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAnimationDataCleanupEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14002c680

// @f4 0x14002c6e0
// IsInArray<BSTEventSink<AnimationDataCleanupEvent> *,BSTArrayHeapAllocator,BSTEventSink<AnimationDataCleanupEvent> *>   bstarrayalg.h:310
namespace f4m_14002c6e0 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkAnimationDataCleanupEventPtrArray& array, BSTEventSinkAnimationDataCleanupEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAnimationDataCleanupEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14002c6e0

// @f4 0x14002c740
// IsInArray<BSTEventSink<AnimationDataSetupEvent> *,ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent> *,BSTEventSink<AnimationDataSetupEvent> *>,BSTArrayHeapAllocator,BSTEventSink<AnimationDataSet   bstarrayalg.h:305
namespace f4m_14002c740 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent>*, BSTEventSink<AnimationDataSetupEvent>*>: tells whether two items are the same.
struct BSTEventSinkAnimationDataSetupEventEqualFunctor {
    bool operator()(const BSTEventSinkAnimationDataSetupEvent* a, const BSTEventSinkAnimationDataSetupEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_3(BSTEventSinkAnimationDataSetupEventPtrArray& array, BSTEventSinkAnimationDataSetupEvent*& key, BSTEventSinkAnimationDataSetupEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAnimationDataSetupEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14002c740

// @f4 0x14002c7a0
// IsInArray<BSTEventSink<AnimationDataSetupEvent> *,BSTArrayHeapAllocator,BSTEventSink<AnimationDataSetupEvent> *>   bstarrayalg.h:310
namespace f4m_14002c7a0 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_4(BSTEventSinkAnimationDataSetupEventPtrArray& array, BSTEventSinkAnimationDataSetupEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAnimationDataSetupEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14002c7a0

// @f4 0x14002c800
// IsInArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>,BSTArrayHeapAllocator,BSTEventSink<B   bstarrayalg.h:305
namespace f4m_14002c800 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTEventSink<BSTGlobalEvent::KillSDMEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSTGlobalEvent_KillSDMEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTGlobalEvent_KillSDMEvent* a, const BSTEventSinkBSTGlobalEvent_KillSDMEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_5(BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray& array, BSTEventSinkBSTGlobalEvent_KillSDMEvent*& key, BSTEventSinkBSTGlobalEvent_KillSDMEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14002c800

// @f4 0x14002c860
// IsInArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSTGlobalEvent::KillSDMEvent> *>   bstarrayalg.h:310
namespace f4m_14002c860 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_6(BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray& array, BSTEventSinkBSTGlobalEvent_KillSDMEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14002c860

// @f4 0x14002c8c0
// IsInArray<BSFixedString,ArrayEqualFunctor<BSFixedString,BSFixedString>,BSTSmallArrayHeapAllocator<8>,BSFixedString>   bstarrayalg.h:305
namespace f4m_14002c8c0 {
// Pointer array that keeps a few entries inline before moving to the heap.  src: RTTI (BSTSmallArray)
struct SmallPointerArray {
    uint32_t capacityAndFlags; // high bit set while the entries are stored inline
    uint32_t pad04;
    union {
        void** heapEntries;
        void* localEntries[1];
    };
    uint32_t size;
};

// Returns whether the array holds the given pointer.  src: reasoned name
bool IsInArray_7(SmallPointerArray* array, void* const& item)
{
    int index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        void** entries = (array->capacityAndFlags & 0x80000000) ? array->localEntries : array->heapEntries;
        if (entries[i] == item)
            index = i;
    }
    return index != -1;
}
}   // namespace f4m_14002c8c0

// @f4 0x14002c930
// IsInArray<BSFixedString,BSTSmallArrayHeapAllocator<8>,BSFixedString>   bstarrayalg.h:310
namespace f4m_14002c930 {
// Pointer array that keeps a few entries inline before moving to the heap.  src: RTTI (BSTSmallArray)
struct SmallPointerArray {
    uint32_t capacityAndFlags; // high bit set while the entries are stored inline
    uint32_t pad04;
    union {
        void** heapEntries;
        void* localEntries[1];
    };
    uint32_t size;
};

// Returns whether the array holds the given pointer.  src: reasoned name
bool IsInArray_8(SmallPointerArray* array, void* const& item)
{
    int index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        void** entries = (array->capacityAndFlags & 0x80000000) ? array->localEntries : array->heapEntries;
        if (entries[i] == item)
            index = i;
    }
    return index != -1;
}
}   // namespace f4m_14002c930

// @f4 0x14002c9a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTab   bstscattertable.h:962
namespace f4m_14002c9a0 {
// Empties a scatter table: calls the given function on the key and value of every used entry, unlinks it and
// releases its key; when asked, also frees the entry array. The free count and index restart at the capacity.

typedef unsigned int uint32_t;

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* heap, int* state);                 // heap initialization
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);  // MemoryManager::Deallocate (src: CommonLibF4)

inline void FreeMemory(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, block, false);
}

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
void BSFixedString_dtor(void* key);  // releases an entry's key

class ScatterTable
{
public:
    struct Entry
    {
        unsigned char key[8];
        unsigned char value[8];
        Entry* next;
    };

    typedef void (*DestroyFunction)(void* key, void* value);

    void BSTScatterTableBase_KillTable(DestroyFunction destroy, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x10];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable(DestroyFunction destroy, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                destroy(entry->key, entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry->key);
            }
            ++entry;
        }
        if (release)
        {
            FreeMemory(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_14002c9a0

// @f4 0x14002ca60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTab   bstscattertable.h:962
namespace f4m_14002ca60 {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSContainer_HashMapDeleter_op_call(void*, void*, void*);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void*, void*);
extern void MemoryManager_Deallocate(void*, void*, int);

struct Elem {
    char pad[8];
    void* ptr;
    void* cb;
};

struct Self {
    uint32_t f0;
    uint32_t count;
    uint32_t f8;
    uint32_t fc;
    char pad[0x10];
    Elem* elems;
};

static void log_release(void* p)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
}

void BSTScatterTableBase_KillTable_2(Self* self, void* ctx, bool release)
{
    Elem* e = self->elems;
    if (e) {
        uint32_t n = self->count;
        if (n) {
            do {
                --n;
                if (e->cb) {
                    BSContainer_HashMapDeleter_op_call(ctx, e, e->ptr);
                    e->cb = nullptr;
                    BSFixedString_dtor(e);
                }
                ++e;
            } while (n);
        }
        if (release) {
            log_release(self->elems);
            self->count = 0;
            self->elems = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t v = self->count;
    self->f8 = v;
    self->fc = v;
}
}   // namespace f4m_14002ca60

// @f4 0x14002cb40
// BSTGlobalEvent::RegisterSink<AnimationDataCleanupEvent>   bstglobalevent.h:58
namespace f4m_14002cb40 {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Descriptor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* DAT_1458cec80;
extern Descriptor* DAT_1458cec18;
extern unsigned char DAT_1458ced00[];

Singleton* BSTGlobalEvent_EventSource_ctor_2(void* source, void* descriptor);
void* BSTEventSource_RegisterSink_2(void* object, void* context);

void* BSTGlobalEvent_RegisterSink(void* context)
{
    Singleton* singleton = DAT_1458cec80;
    if (singleton == NULL)
    {
        singleton = BSTGlobalEvent_EventSource_ctor_2(DAT_1458ced00, &DAT_1458cec18->unknown010);
        DAT_1458cec80 = singleton;
    }
    return BSTEventSource_RegisterSink_2(&singleton->unknown010, context);
}
}   // namespace f4m_14002cb40

// @f4 0x14002cb90
// BSTGlobalEvent::RegisterSink<AnimationDataSetupEvent>   bstglobalevent.h:58
namespace f4m_14002cb90 {
extern void* DAT_1458cec78;
extern char DAT_1458cec90[];
extern void* DAT_1458cec18;
extern "C" void* BSTGlobalEvent_EventSource_ctor(void* p, void* q);
extern "C" void BSTEventSource_RegisterSink(void* p, void* q);

void BSTGlobalEvent_RegisterSink_2(void* arg)
{
    void* p = DAT_1458cec78;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor(DAT_1458cec90, (char*)DAT_1458cec18 + 0x10);
        DAT_1458cec78 = p;
    }
    BSTEventSource_RegisterSink((char*)p + 0x10, arg);
}
}   // namespace f4m_14002cb90

// @f4 0x14002cbe0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterT   bstscattertable.h:438
namespace f4m_14002cbe0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_14002cbe0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_14002cbe0* m_next;     // 10

	ScatterEntry_14002cbe0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_14002cbe0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14002cbe0* a_entry, ScatterEntry_14002cbe0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_14002cbe0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_14002cbe0* m_eolPtr;   // 10

	ScatterEntry_14002cbe0* BSTScatterTableKernel_GetNewEntry(ScatterEntry_14002cbe0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_14002cbe0* Find(ScatterEntry_14002cbe0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_14002cbe0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_14002cbe0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_14002cbe0::BSTScatterTableKernel_SetAt(ScatterEntry_14002cbe0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_14002cbe0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_14002cbe0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_14002cbe0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_14002cbe0* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_14002cbe0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_14002cbe0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_14002cbe0), entry, sizeof(ScatterEntry_14002cbe0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14002cbe0

// @f4 0x14002cd50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTab   bstscattertable.h:1058
namespace f4m_14002cd50 {
struct EarlyFormTableTag {};

template <class Key, class Value, class Tag>
struct BSTScatterTable {
    void Grow();

    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

typedef BSTScatterTable<unsigned long long, unsigned long long, EarlyFormTableTag> FormTable;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(FormTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(FormTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        table->Grow();
    }
}
}   // namespace f4m_14002cd50

// @f4 0x14002ce60
// BSTArray<BSTEventSink<AnimationDataCleanupEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<AnimationDataCleanupEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14002ce60 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14002ce60

// @f4 0x14002ce80
// BSTArray<BSTEventSink<AnimationDataSetupEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<AnimationDataSetupEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14002ce80 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14002ce80

// @f4 0x14002cea0
// BSTArray<ImportantEventData,BSTArrayHeapAllocator>::BSTArray<ImportantEventData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14002cea0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14002cea0

// @f4 0x14002cfe0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:43
namespace f4m_14002cfe0 {
void BSTArrayBase_ctor(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

Object* BSTArray_ctor_5(Object* object)
{
    object->unknown000 = 0x80000000;
    BSTArrayBase_ctor(&object->unknown010);
    return object;
}
}   // namespace f4m_14002cfe0

// @f4 0x14002d0b0
// BSTEventSource<AnimationDataCleanupEvent>::BSTEventSource<AnimationDataCleanupEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14002d0b0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_14002d0b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14002d120
// BSTEventSource<AnimationDataSetupEvent>::BSTEventSource<AnimationDataSetupEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14002d120 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor_2(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_14002d120
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14002d210
// BSTScatterTableDefaultKVStorage<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *>::BSTScatterTableDefaultKVStorage<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *>   bstscattertable.h:1611
namespace f4m_14002d210 {
void BSFixedString_ctor_3(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_3(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14002d210

// @f4 0x14002d240
// BSTScatterTableEntry<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificD   bstscattertable.h:70
namespace f4m_14002d240 {
extern "C" void BSFixedString_ctor_3(void*, uint64_t, uint64_t, void*);

struct S {
    uint64_t f0, f8, f10;
};

void* BSTScatterTableEntry_ctor(void* self, void* a2, void* a3, void** a4)
{
    BSFixedString_ctor_3(self, (uint64_t)a3, (uint64_t)a3, a4);
    ((S*)self)->f8 = (uint64_t)*a4;
    ((S*)self)->f10 = (uint64_t)a2;
    return self;
}
}   // namespace f4m_14002d240

// @f4 0x14002d400
// BSTSmallArray<BSFixedString,1>::BSTSmallArray<BSFixedString,1>   bstsmallarray.inl:165
namespace f4m_14002d400 {
extern "C" void BSTArray_ctor(void* self);
void* BSTSmallArray_ctor(void* self) { BSTArray_ctor(self); return self; }
}   // namespace f4m_14002d400

// @f4 0x14002d420
// BSTSmallArray<BSFixedString,1>::BSTSmallArray<BSFixedString,1>   bstsmallarray.inl:129
namespace f4m_14002d420 {
struct S { uint32_t f0; char pad[0xc]; void* f10; };
extern "C" void BSTArrayBase_ctor(void* p);
S* BSTSmallArray_ctor_2(S* self) { self->f0 = 0x80000000u; BSTArrayBase_ctor(&self->f10); return self; }
}   // namespace f4m_14002d420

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

// @f4 0x14002d670
// BSResource::ID::ID   bsresourceid.h:104
namespace f4m_14002d670 {
void BSResource_FileID_ctor(void*, uint32_t, uint32_t);

void* BSResource_ID_ctor_2(void* self, uint32_t a, uint32_t b, uint32_t c)
{
    BSResource_FileID_ctor(self, b, c);
    *(uint32_t*)((char*)self + 8) = a;
    return self;
}
}   // namespace f4m_14002d670

// @f4 0x14002d6b0
// BSTArray<BSTEventSink<AnimationDataCleanupEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<AnimationDataCleanupEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14002d6b0 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14002d6b0

// @f4 0x14002d6f0
// BSTArray<BSTEventSink<AnimationDataSetupEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<AnimationDataSetupEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14002d6f0 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAnimationDataSetupEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14002d6f0

// @f4 0x14002d730
// BSTArray<ImportantEventData,BSTArrayHeapAllocator>::~BSTArray<ImportantEventData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14002d730 {
void BSTArray_DestructItems(void*, uint32_t, uint32_t);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct S : BSTArrayHeapAllocator {
    uint32_t size;
};

void BSTArray_dtor_3(S* self)
{
    if (self->data) {
        BSTArray_DestructItems(self, 0, self->size);
        self->Deallocate();
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_14002d730

// @f4 0x14002d770
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::~BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:155
namespace f4m_14002d770 {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct _14002d770_Elem {
    uint8_t bytes[8];
};

struct _SmallArr_14002d770 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[8];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_14002d770();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_14002d770::Clear_14002d770() {
    if (Data()) {
        uint32_t n = size;
        _14002d770_Elem* p = (_14002d770_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_14002d770

// @f4 0x14002d870
// BSTEventSource<AnimationDataCleanupEvent>::~BSTEventSource<AnimationDataCleanupEvent>
namespace f4m_14002d870 {
struct AnimationDataCleanupEventSink;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct AnimationDataCleanupEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<AnimationDataCleanupEvent>
struct AnimationDataCleanupEventSource {
    BSSpinLock lock;
    AnimationDataCleanupEventSinkPtrArray sinks;
    AnimationDataCleanupEventSinkPtrArray pendingRegisters;
    AnimationDataCleanupEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void AnimationDataCleanupEventSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14002d870

// @f4 0x14002d910
// BSTEventSource<AnimationDataSetupEvent>::~BSTEventSource<AnimationDataSetupEvent>
namespace f4m_14002d910 {
struct AnimationDataSetupEventSink;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct AnimationDataSetupEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<AnimationDataSetupEvent>
struct AnimationDataSetupEventSource {
    BSSpinLock lock;
    AnimationDataSetupEventSinkPtrArray sinks;
    AnimationDataSetupEventSinkPtrArray pendingRegisters;
    AnimationDataSetupEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_2();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void AnimationDataSetupEventSource::BSTEventSource_dtor_2()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14002d910

// @f4 0x14002d9e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTab   bstscattertable.h:1024
namespace f4m_14002d9e0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14002d9e0

// @f4 0x14002dba0
// BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>::~EventSource<AnimationDataCleanupEvent>
namespace f4m_14002dba0 {
extern void* DAT_1458cec80;
void BSTEventSource_dtor(void*);

namespace BSTGlobalEvent { struct KillSDMEvent {}; }
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

typedef BSTEventSink<BSTGlobalEvent::KillSDMEvent> Sink;

void BSTGlobalEvent_EventSource_dtor(Sink* self)
{
    BSTEventSource_dtor((char*)self + 0x10);
    self->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::BSTEventSink();
    DAT_1458cec80 = 0;
}
}   // namespace f4m_14002dba0

// @f4 0x14002dbd0
// BSTGlobalEvent::EventSource<AnimationDataSetupEvent>::~EventSource<AnimationDataSetupEvent>
namespace f4m_14002dbd0 {
extern void* DAT_1458cec78;
void BSTEventSource_dtor_2(void*);

namespace BSTGlobalEvent { struct KillSDMEvent {}; }
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

typedef BSTEventSink<BSTGlobalEvent::KillSDMEvent> Sink;

void BSTGlobalEvent_EventSource_dtor_2(Sink* self)
{
    BSTEventSource_dtor_2((char*)self + 0x10);
    self->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::BSTEventSink();
    DAT_1458cec78 = 0;
}
}   // namespace f4m_14002dbd0

// @f4 0x14002dc00
// `anonymous namespace'::BehaviorGraphSpecificData::~BehaviorGraphSpecificData
namespace f4m_14002dc00 {
void BSFixedString_dtor(void*);
void BSTArray_DestructItems(void*, uint32_t, uint32_t);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct S : BSTArrayHeapAllocator {
    uint32_t size;
};

void BehaviorGraphSpecificData_dtor(S* self)
{
    BSFixedString_dtor((char*)self + 0x18);
    if (self->data) {
        BSTArray_DestructItems(self, 0, self->size);
        self->Deallocate();
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_14002dc00

// @f4 0x14002dc50
// ImportantEventData::~ImportantEventData
namespace f4m_14002dc50 {
void BSTArray_dtor_4(void*);
void BSFixedString_dtor(void*);

void ImportantEventData_dtor(char* self)
{
    BSTArray_dtor_4(self + 8);
    BSFixedString_dtor(self);
}
}   // namespace f4m_14002dc50

// @f4 0x14002dd90
// BSContainer::HashMapDeleter<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *>::operator()   bsthashmaputils.h:36
namespace f4m_14002dd90 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(void*);
void BSTArray_DestructItems(void*, uint32_t, uint32_t);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct S : BSTArrayHeapAllocator {
    uint32_t size;
};

int BSContainer_HashMapDeleter_op_call(void*, void*, S* p)
{
    if (p) {
        BSFixedString_dtor((char*)p + 0x18);
        if (p->data) {
            BSTArray_DestructItems(p, 0, p->size);
            p->Deallocate();
            p->size = 0;
        }
        BSTArrayBase_dtor(&p->size);
        BSTArrayHeapAllocator_dtor(p);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return true;
}
}   // namespace f4m_14002dd90

// @f4 0x14002de40
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >::`scalar deleting destructor'
namespace f4m_14002de40 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14002de40

// @f4 0x14002de90
// BSTEventSink<AnimationDataCleanupEvent>::`scalar deleting destructor'
namespace f4m_14002de90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4b930;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4b930;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14002de90

// @f4 0x14002dee0
// BSTEventSink<AnimationDataSetupEvent>::`scalar deleting destructor'
namespace f4m_14002dee0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4b918;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4b918;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14002dee0

// @f4 0x14002df30
// BSTEventSink<BSTGlobalEvent::KillSDMEvent>::`scalar deleting destructor'
namespace f4m_14002df30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4b900;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor_3(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4b900;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14002df30

// @f4 0x14002df80
// BSTScatterTableEntry<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14002df80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_14002df80

// @f4 0x14002dfe0
// BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>::`scalar deleting destructor'
namespace f4m_14002dfe0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_1458cec80;

struct EventSource14002dfe0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource14002dfe0* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource14002dfe0* EventSource14002dfe0::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_1458cec80 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14002dfe0

// @f4 0x14002e050
// BSTGlobalEvent::EventSource<AnimationDataSetupEvent>::`scalar deleting destructor'
namespace f4m_14002e050 {
extern void* DAT_1458cec78;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void BSTEventSource_dtor_2(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(EventSinkObject* object, uint32_t flags)
{
    BSTEventSource_dtor_2(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_1458cec78 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14002e050

// @f4 0x14002e0c0
// BSFixedString::`scalar deleting destructor'
namespace f4m_14002e0c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSFixedString_dtor(void* object);

void* BSFixedString_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BSFixedString_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14002e0c0

// @f4 0x14002e120
// `anonymous namespace'::BehaviorGraphSpecificData::`scalar deleting destructor'
namespace f4m_14002e120 {
struct ArrayOwner {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
    uint32_t padding;
    BSSpinLock lock;
};

extern "C" {
void BSFixedString_dtor(BSSpinLock* lock);
void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
}

// src: scalar deleting destructor for the array owner.
ArrayOwner* DestroyArrayOwner(ArrayOwner* self, uint32_t flags)
{
    BSFixedString_dtor(&self->lock);
    if (self->allocator.data) {
        BSTArray_DestructItems(&self->allocator, 0, self->array.size);
        self->allocator.Deallocate();
        self->array.size = 0;
    }
    BSTArrayBase_dtor(&self->array);
    BSTArrayHeapAllocator_dtor(&self->allocator);

    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14002e120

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

// @f4 0x14002e260
// ImportantEventData::`scalar deleting destructor'
namespace f4m_14002e260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_dtor_4(void*, int);
void BSFixedString_dtor(void*);

void* ImportantEventData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTArray_dtor_4((char*)apArg1 + 8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace f4m_14002e260

// @f4 0x14002e2d0
// BSTArray<BSTEventSink<AnimationDataCleanupEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14002e2d0 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_3(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_3(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_14002e2d0

// @f4 0x14002e330
// BSTArray<BSTEventSink<AnimationDataSetupEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14002e330 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_4(BSTEventSinkAnimationDataSetupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataSetupEventPtrArray::BSTArray_Add_4(BSTEventSinkAnimationDataSetupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataSetupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataSetupEvent**>(data)[index]) BSTEventSinkAnimationDataSetupEvent*(item);
    }
    return index;
}
}   // namespace f4m_14002e330

// @f4 0x14002e390
// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14002e390 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_5(BSTEventSinkBSTGlobalEvent_KillSDMEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::BSTArray_Add_5(BSTEventSinkBSTGlobalEvent_KillSDMEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSTGlobalEvent_KillSDMEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(data)[index]) BSTEventSinkBSTGlobalEvent_KillSDMEvent*(item);
    }
    return index;
}
}   // namespace f4m_14002e390

// @f4 0x14002e480
// BSTArray<BSTEventSink<AnimationDataCleanupEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14002e480 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
}
}   // namespace f4m_14002e480

// @f4 0x14002e4c0
// BSTArray<BSTEventSink<AnimationDataSetupEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14002e4c0 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAnimationDataSetupEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAnimationDataSetupEvent*));
}
}   // namespace f4m_14002e4c0

// @f4 0x14002e500
// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14002e500 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTGlobalEvent_KillSDMEvent*));
}
}   // namespace f4m_14002e500

// @f4 0x14002e540
// BSTArray<ImportantEventData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14002e540 {
struct ImportantEventData;  // ImportantEventData

// BSTArray<ImportantEventData, BSTArrayHeapAllocator>
struct ImportantEventDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ImportantEventDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(ImportantEventData) */);
}
}   // namespace f4m_14002e540

// @f4 0x14002e580
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::AddUninitialized   bstarray.inl:731
namespace f4m_14002e580 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_AddUninitialized(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace f4m_14002e580

// @f4 0x14002e5c0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >::Allocate   bstarray.h:838
namespace f4m_14002e5c0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 8); }
}   // namespace f4m_14002e5c0

// @f4 0x14002e5d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14002e5d0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::BehaviorGraphSpecificData*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::BehaviorGraphSpecificData*>>
struct BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry), 0, false);
}
}   // namespace f4m_14002e5d0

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

// @f4 0x14002e660
// BSTArray<BSTEventSink<AnimationDataCleanupEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14002e660 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_14002e660

// @f4 0x14002e690
// BSTArray<BSTEventSink<AnimationDataSetupEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14002e690 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAnimationDataSetupEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14002e690

// @f4 0x14002e6c0
// BSTArray<ImportantEventData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14002e6c0 {
extern "C" void BSTArray_DestructItems(void*, uint32_t, uint32_t);
struct S { void* data; char pad[8]; uint32_t count; };
void BSTArray_Clear_2(S* self, bool freeFlag)
{
    if (self->data) {
        BSTArray_DestructItems(self, 0, self->count);
        if (freeFlag)
            ((BSTArrayHeapAllocator*)self)->Deallocate();
        self->count = 0;
    }
}
}   // namespace f4m_14002e6c0

// @f4 0x14002e700
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::Clear   bstarray.inl:1188
namespace f4m_14002e700 {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
struct S { uint32_t flags; char pad[4]; void* data; uint32_t count; };
void BSTArray_Clear_3(S* self, bool freeFlag)
{
    uint32_t sign = self->flags >> 31;
    void** f = (void**)((uint8_t*)self + 8);
    void* data = sign ? (void*)f : *f;
    if (!data)
        return;
    uint32_t n = self->count;
    void* p = sign ? (void*)f : *f;
    if (n) {
        uint64_t cnt = n;
        while (cnt) {
            BSFixedString_dtor(p);
            p = (uint8_t*)p + 8;
            --cnt;
        }
    }
    if (freeFlag)
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
    self->count = 0;
}
}   // namespace f4m_14002e700

// @f4 0x14002e780
// BSResource::StreamBase::Close   bsresourcestreambase.h:128
namespace f4m_14002e780 {
// Reasoned: atomically clears flags 1-3 (0x0c) and notifies (virtual at 0x10).
class FUN_14002e780_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Changed(); // 0x10

    void BSResource_StreamBase_Close();

    uint32_t      unk08;
    volatile long flags; // 0x0c
};

void FUN_14002e780_Object::BSResource_StreamBase_Close()
{
    long old;
    do
    {
        old = flags;
    } while (_InterlockedCompareExchange(&flags, old & ~0xe, old) != old);
    Changed();
}
}   // namespace f4m_14002e780

// @f4 0x14002e7b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterT   bstscattertable.h:209
namespace f4m_14002e7b0 {
struct ReferenceObject;
struct TaskContext;

struct ReferencePtr
{
    ReferenceObject* object;
};

struct ReferenceTask
{
    ReferencePtr target;
    ReferenceObject* source;
    TaskContext* context;
};

ReferencePtr* BSFixedString_ctor_3(ReferencePtr* destination, const ReferencePtr* source);

void BSTScatterTableKernel_ConstructEntry(ReferenceTask* task, TaskContext* context,
                   const ReferencePtr& target, const ReferencePtr& source)
{
    if (task)
    {
        BSFixedString_ctor_3(&task->target, &target);
        task->source = source.object;
        task->context = context;
    }
}
}   // namespace f4m_14002e7b0

// @f4 0x14002e810
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >::Deallocate   bstarray.h:847
namespace f4m_14002e810 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_14002e810

// @f4 0x14002e820
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14002e820 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14002e820

// @f4 0x14002e9c0
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::DestructItems   bstarray.inl:1452
namespace f4m_14002e9c0 {
void BSFixedString_dtor(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_DestructItems_2(ElementArray* object, uint32_t index, uint32_t count)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        BSFixedString_dtor(current);
        ++current;
    }
}
}   // namespace f4m_14002e9c0

// @f4 0x14002ea20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterT   bstscattertable.h:301
namespace f4m_14002ea20 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_14002ea20

// @f4 0x14002ea80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTab   bstscattertable.h:1133
namespace f4m_14002ea80 {
// Looks a 64-bit key up in a scatter table; when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl(const uint64_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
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

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_14002ea80

// @f4 0x14002eb40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterT   bstscattertable.h:236
namespace f4m_14002eb40 {
// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::BehaviorGraphSpecificData*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values `anonymous_namespace'::BehaviorGraphSpecificData*: the counts of a hash table.
struct BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* entries)
{
    BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14002eb40

// @f4 0x14002ec00
// BSTSingletonSDM<`anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14002ec00 {
extern unsigned char DAT_1458cec30[];
extern void* DAT_1458cec20;
void* BehaviorGraphSpecificDataLookupSingleton_ctor(void*);

void BSTSingletonSDM_InitSDM_3()
{
    if (DAT_1458cec20 == 0)
    {
        DAT_1458cec20 = BehaviorGraphSpecificDataLookupSingleton_ctor(DAT_1458cec30);
    }
}
}   // namespace f4m_14002ec00

// @f4 0x14002ec30
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton> > >::Ini   bstsingleton.h:101
namespace f4m_14002ec30 {
extern void* DAT_1458cec20;
extern char DAT_1458cec30;
extern "C" void* BehaviorGraphSpecificDataLookupSingleton_ctor(void*);
void BSTSingletonSDMBase_InitSDM_3()
{
    if (!DAT_1458cec20)
        DAT_1458cec20 = BehaviorGraphSpecificDataLookupSingleton_ctor(&DAT_1458cec30);
}
}   // namespace f4m_14002ec30

// @f4 0x14002ec60
// BSTArray<BSFixedString,BSTSmallArrayHeapAllocator<8> >::InitialReserve   bstarray.inl:1486
namespace f4m_14002ec60 {
template<unsigned N> class BSTSmallArrayHeapAllocator {};
extern "C" void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);
struct S { char pad[0x10]; BSTArrayBase arr; };
void BSTArray_InitialReserve(S* self, uint32_t n)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > f((BSTSmallArrayHeapAllocator<8>*)self);
    BSTArrayBase_InitialReserve(&self->arr, &f, n, 8);
}
}   // namespace f4m_14002ec60

// @f4 0x14002ecc0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14002ecc0 {
struct I { virtual void fn(uint32_t) {} };
extern I* DAT_1458cec80;
void BSTSingletonSDM_KillSDM()
{
    I* p = DAT_1458cec80;
    if (p) {
        p->fn(0);
        DAT_1458cec80 = nullptr;
    }
}
}   // namespace f4m_14002ecc0

// @f4 0x14002ecf0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14002ecf0 {
// BSTGlobalEvent::EventSource<AnimationDataSetupEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAnimationDataSetupEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAnimationDataSetupEvent();
};

extern BSTGlobalEvent_EventSourceAnimationDataSetupEvent* g_1458cec78;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceAnimationDataSetupEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAnimationDataSetupEventSingleton::KillSDM()
{
    if (g_1458cec78) {
        g_1458cec78->~BSTGlobalEvent_EventSourceAnimationDataSetupEvent();
        g_1458cec78 = nullptr;
    }
}
}   // namespace f4m_14002ecf0

// @f4 0x14002ed20
// BSTSingletonSDM<`anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14002ed20 {
// `anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton {
public:
    virtual ~Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton();
};

extern Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton* g_1458cec20;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_BehaviorGraphSpecificDataLookupSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BehaviorGraphSpecificDataLookupSingletonSingleton::KillSDM()
{
    if (g_1458cec20) {
        g_1458cec20->~Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton();
        g_1458cec20 = nullptr;
    }
}
}   // namespace f4m_14002ed20

// @f4 0x14002ed50
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_14002ed50 {
// BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAnimationDataCleanupEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAnimationDataCleanupEvent();
};

extern BSTGlobalEvent_EventSourceAnimationDataCleanupEvent* g_1458cec80;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>>>
struct BSTGlobalEvent_EventSourceAnimationDataCleanupEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAnimationDataCleanupEventSingleton::KillSDM()
{
    if (g_1458cec80) {
        g_1458cec80->~BSTGlobalEvent_EventSourceAnimationDataCleanupEvent();
        g_1458cec80 = nullptr;
    }
}
}   // namespace f4m_14002ed50

// @f4 0x14002ed80
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_14002ed80 {
// BSTGlobalEvent::EventSource<AnimationDataSetupEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAnimationDataSetupEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAnimationDataSetupEvent();
};

extern BSTGlobalEvent_EventSourceAnimationDataSetupEvent* g_1458cec78;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>>>
struct BSTGlobalEvent_EventSourceAnimationDataSetupEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAnimationDataSetupEventSDMBase::KillSDM()
{
    if (g_1458cec78) {
        g_1458cec78->~BSTGlobalEvent_EventSourceAnimationDataSetupEvent();
        g_1458cec78 = nullptr;
    }
}
}   // namespace f4m_14002ed80

// @f4 0x14002edb0
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BehaviorGraphSpecificDataLookupSingleton> > >::Kil   bstsingleton.h:128
namespace f4m_14002edb0 {
// `anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton {
public:
    virtual ~Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton();
};

extern Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton* g_1458cec20;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton>>>
struct Anonymous_namespace_BehaviorGraphSpecificDataLookupSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BehaviorGraphSpecificDataLookupSingletonSDMBase::KillSDM()
{
    if (g_1458cec20) {
        g_1458cec20->~Anonymous_namespace_BehaviorGraphSpecificDataLookupSingleton();
        g_1458cec20 = nullptr;
    }
}
}   // namespace f4m_14002edb0

// @f4 0x14002ede0
// BSTArray<BSTEventSink<AnimationDataCleanupEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14002ede0 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAnimationDataCleanupEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
}
}   // namespace f4m_14002ede0

// @f4 0x14002ee10
// BSTArray<BSTEventSink<AnimationDataSetupEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14002ee10 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAnimationDataSetupEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkAnimationDataSetupEvent*));
}
}   // namespace f4m_14002ee10

// @f4 0x14002ee40
// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14002ee40 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTGlobalEvent_KillSDMEvent*));
}
}   // namespace f4m_14002ee40

// @f4 0x14002ee70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterT   bstscattertable.h:148
namespace f4m_14002ee70 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14002ee70

// @f4 0x14002ee80
// BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_14002ee80 {
struct GlobalService
{
    virtual void unknown000(bool releaseMemory) = 0;
};

extern GlobalService* DAT_1458cec80;

void BSTEventSource_UnregisterSink(void* source, void* destination);

int BSTGlobalEvent_EventSource_ProcessEvent(void* destination, void* flags, void* source)
{
    BSTEventSource_UnregisterSink(source, destination);
    GlobalService* service = DAT_1458cec80;
    if (service != NULL)
    {
        service->unknown000(false);
        DAT_1458cec80 = NULL;
    }
    return 0;
}
}   // namespace f4m_14002ee80

// @f4 0x14002eec0
// BSTGlobalEvent::EventSource<AnimationDataSetupEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_14002eec0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct AnimationDataSetupEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent >* g_1458cec78;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<AnimationDataSetupEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink(this);
    if (g_1458cec78) {
        g_1458cec78->~EventSource();
        g_1458cec78 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_14002eec0

// @f4 0x14002f100
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >::Reallocate   bstarray.h:844
namespace f4m_14002f100 {
void BSTSmallArrayHeapAllocatorCore_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

struct S { char pad[8]; void* p; };

void BSTArrayAllocatorFunctor_Reallocate(S* self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(self->p, a, b, c, d, e, 8);
}
}   // namespace f4m_14002f100

// @f4 0x14002f130
// BSTSmallArrayHeapAllocator<8>::Reallocate   bstsmallarray.inl:50
namespace f4m_14002f130 {
void BSTSmallArrayHeapAllocatorCore_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

void BSTSmallArrayHeapAllocator_Reallocate(void* self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(self, a, b, c, d, e, 8);
}
}   // namespace f4m_14002f130

// @f4 0x14002f160
// BSTEventSource<AnimationDataCleanupEvent>::RegisterSink   bstevent.h:131
namespace f4m_14002f160 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14002f160

// @f4 0x14002f310
// BSTEventSource<AnimationDataSetupEvent>::RegisterSink   bstevent.h:131
namespace f4m_14002f310 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14002f310

// @f4 0x14002f4c0
// BSTEventSource<BSTGlobalEvent::KillSDMEvent>::RegisterSink   bstevent.h:131
namespace f4m_14002f4c0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_3(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14002f4c0

// @f4 0x14002f670
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTab   bstscattertable.h:916
namespace f4m_14002f670 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct EarlyFormTableTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, EarlyFormTableTag> EarlyFormScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    EarlyFormScatterTable* table,
    EarlyFormScatterTable::Entry* entries,
    uint32_t hash,
    EarlyFormScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, EarlyFormTableTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, EarlyFormTableTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14002f670

// @f4 0x14002f790
// BSTArray<BSTEventSink<AnimationDataCleanupEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14002f790 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    size -= count;
}
}   // namespace f4m_14002f790

// @f4 0x14002f7f0
// BSTArray<BSTEventSink<AnimationDataSetupEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14002f7f0 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkAnimationDataSetupEventPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkAnimationDataSetupEvent*));
    size -= count;
}
}   // namespace f4m_14002f7f0

// @f4 0x14002f850
// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14002f850 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_3(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::BSTArray_RemoveFast_3(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBSTGlobalEvent_KillSDMEvent*));
    size -= count;
}
}   // namespace f4m_14002f850

// @f4 0x14002f8b0
// BSTArray<ImportantEventData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14002f8b0 {
struct ImportantEventData;  // ImportantEventData
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<ImportantEventData, BSTArrayHeapAllocator>
struct ImportantEventDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void ImportantEventDataArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 40  /* sizeof(ImportantEventData) */);
}
}   // namespace f4m_14002f8b0

// @f4 0x14002f900
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterT   bstscattertable.h:370
namespace f4m_14002f900 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14002f900

// @f4 0x14002fa50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTab   bstscattertable.h:1077
namespace f4m_14002fa50 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash();  // grows the table
    void BSTScatterTableBase_SetAtImpl_2(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_2(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_14002fa50

// @f4 0x14002fb40
// BSTEventSource<AnimationDataCleanupEvent>::UnregisterSink   bstevent.h:166
namespace f4m_14002fb40 {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_14002fb40

// @f4 0x14002fce0
// BSTEventSource<AnimationDataSetupEvent>::UnregisterSink   bstevent.h:166
namespace f4m_14002fce0 {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_14002fce0

// @f4 0x14002fe80
// BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink   bstevent.h:166
namespace f4m_14002fe80 {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_14002fe80

// @f4 0x1429a2230
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a2240 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a2240

// @f4 0x1429a2240
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a2250 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a2250

// @f4 0x142b524d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b524e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b524e0
