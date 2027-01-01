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

// @f4 0x14002ee70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,`anonymous namespace'::BehaviorGraphSpecificData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterT   bstscattertable.h:148
namespace f4m_14002ee70 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14002ee70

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
