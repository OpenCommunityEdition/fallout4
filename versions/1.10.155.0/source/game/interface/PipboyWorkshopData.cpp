#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x140c47ce0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c47cf0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c47cf0

// @f4 0x140c47d30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c47d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c47d40

// @f4 0x140c47d80
// PipboyWorkshopData::PipboyWorkshopData   pipboyworkshopdata.cpp:41
namespace f4m_140c47d90 {
// addr: 0x140c47d90
// src: RTTI, PC_PDB_2019 0x140c47d90 (PipboyWorkshopData constructor; member names from the class layout
// of the same build, the three tables are named by address)

class PipboyThrottleManager;
class PipboyValue;

extern void* DAT_142d2cba8[];   // table for the PipboyDataGroup part
extern void* DAT_142d2cbd0[];   // table for the actor value event sink part
extern void* DAT_142d2cbe8[];   // table for the workshop mode event sink part
extern char DAT_143786198[];
extern char DAT_14378619c[];
extern char DAT_1437861a0[];

struct HashMap_140c47d90
{
    uint8_t pad00[0xc];
    uint32_t uiSize;        // 0C
    uint32_t uiFree;        // 10
    uint32_t uiGood;        // 14
    void* pEntrySentinel;   // 18
    uint8_t pad20[0x8];
    void* pEntries;         // 28

    void SetEmpty(void* apSentinel) throw()
    {
        uiSize = 0;
        uiFree = 0;
        uiGood = 0;
        pEntrySentinel = apSentinel;
        pEntries = 0;
    }
};

struct PipboyWorkshopData_140c47d90;

void PipboyDataGroup_ctor(PipboyWorkshopData_140c47d90* apThis, PipboyThrottleManager& arThrottleManager, PipboyValue& arValue);

struct PipboyWorkshopData_140c47d90
{
    void** vtblDataGroup;                      // 00
    uint8_t pad08[0x90];
    void** vtblActorValueSink;                 // 98
    void** vtblWorkshopModeSink;               // A0
    PipboyValue* rWorkshopArray;               // A8
    HashMap_140c47d90 WorkshopMap;             // B0
    HashMap_140c47d90 RatingUpdateFunctions;   // E0
    HashMap_140c47d90 GetValueFunctions;       // 110

    PipboyWorkshopData_140c47d90* PipboyWorkshopData_ctor(PipboyThrottleManager& arThrottleManager, PipboyValue& arWorkshopArray);
};

PipboyWorkshopData_140c47d90* PipboyWorkshopData_140c47d90::PipboyWorkshopData_ctor(PipboyThrottleManager& arThrottleManager, PipboyValue& arWorkshopArray)
{
    PipboyDataGroup_ctor(this, arThrottleManager, arWorkshopArray);
    rWorkshopArray = &arWorkshopArray;
    vtblDataGroup = DAT_142d2cba8;
    vtblActorValueSink = DAT_142d2cbd0;
    vtblWorkshopModeSink = DAT_142d2cbe8;
    WorkshopMap.SetEmpty(DAT_143786198);
    RatingUpdateFunctions.SetEmpty(DAT_14378619c);
    GetValueFunctions.SetEmpty(DAT_1437861a0);
    return this;
}
}   // namespace f4m_140c47d90

// @f4 0x140c48720
// PipboyWorkshopData::DoClearData   pipboyworkshopdata.cpp:47
namespace f4m_140c48730 {
struct Entry_140c48730
{
    void* key;                  // 0x00
    void* value;                // 0x08
    Entry_140c48730* next;      // 0x10
};

void PipboyArray_Clear(void* object);
void BSTScatterTableKernel_NoOpFunctor(Entry_140c48730* entry, void** value);
void BSTScatterTableKernel_NoOpFunctor_2(Entry_140c48730* entry, void** value);
void BSTScatterTableKernel_NoOpFunctor_3(Entry_140c48730* entry, void** value);
void BSFixedStringCS_dtor(Entry_140c48730* entry);     // key (BSFixedString) release

// BSTScatterTable layout: capacity 0x0C, free 0x10, good 0x14, sentinel 0x18, entries 0x28.
struct ScatterTable_140c48730
{
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;          // 0x0C
    uint32_t free;              // 0x10
    uint32_t good;              // 0x14
    void* sentinel;             // 0x18
    uint64_t pad20;
    Entry_140c48730* entries;   // 0x28

    void ResetFree() { free = capacity; good = capacity; }
};

struct TableA_140c48730 : ScatterTable_140c48730
{
    void Clear()
    {
        Entry_140c48730* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
            capacity = 0;
        free = capacity;
        good = capacity;
    }
};

struct TableB_140c48730 : ScatterTable_140c48730
{
    void Clear()
    {
        Entry_140c48730* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                    entry->next = 0;
                    BSFixedStringCS_dtor(entry);
                }
                ++entry;
            }
        }
        else
            capacity = 0;
        free = capacity;
        good = capacity;
    }
};

struct TableC_140c48730 : ScatterTable_140c48730
{
    void Clear()
    {
        Entry_140c48730* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->value);
                    entry->next = 0;
                    BSFixedStringCS_dtor(entry);
                }
                ++entry;
            }
        }
        else
            capacity = 0;
        free = capacity;
        good = capacity;
    }
};

// src: packet owner (PipboyWorkshopData, virtual function slot 2)
class PipboyWorkshopData
{
public:
    virtual void Unk00();
    virtual void Unk08();
    void PipboyWorkshopData_DoClearData();

    uint8_t pad008[0xa0];
    void* pipboyObject;         // 0xA8
    TableA_140c48730 tableA;    // 0xB0
    TableC_140c48730 tableC;    // 0xE0
    TableB_140c48730 tableB;    // 0x110
};

void PipboyWorkshopData::PipboyWorkshopData_DoClearData()
{
    PipboyArray_Clear(pipboyObject);
    {
        ScatterTable_140c48730* table = &tableA;
        Entry_140c48730* entry = table->entries;
        if (entry)
        {
            uint32_t remaining = table->capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
            table->capacity = 0;
        table->free = table->capacity;
        table->good = table->capacity;
    }
    {
        ScatterTable_140c48730* table = &tableB;
        Entry_140c48730* entry = table->entries;
        if (entry)
        {
            uint32_t remaining = table->capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->value);
                    entry->next = 0;
                BSFixedStringCS_dtor(entry);
                }
                ++entry;
            }
        }
        else
            table->capacity = 0;
        table->free = table->capacity;
        table->good = table->capacity;
    }
    {
        ScatterTable_140c48730* table = &tableC;
        Entry_140c48730* entry = table->entries;
        if (entry)
        {
            uint32_t remaining = table->capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->value);
                    entry->next = 0;
                BSFixedStringCS_dtor(entry);
                }
                ++entry;
            }
        }
        else
            table->capacity = 0;
        table->free = table->capacity;
        table->good = table->capacity;
    }
}
}   // namespace f4m_140c48730

// @f4 0x140c48ec0
// PipboyWorkshopData::UpdateWorkshopRatings   pipboyworkshopdata.cpp:152
namespace f4m_140c48ed0 {
struct BSFixedString {
    const char* text;
};

extern void BSCRC32_GenerateCRC(unsigned* result, const char* key, unsigned seed);
extern void BSFixedStringCS_ctor(BSFixedString* owned, const BSFixedString* source);
extern void BSFixedStringCS_dtor(BSFixedString* owned);

template <class Value>
struct PropertyIndex {
    struct Entry {
        BSFixedString key;
        Value value;
        Entry* next;
    };
    unsigned long long tableStorage;
    unsigned allocation;
    unsigned capacity;
    unsigned freeCount;
    unsigned freePosition;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    Entry* locate(const BSFixedString& key) const {
        unsigned hash;
        BSCRC32_GenerateCRC(&hash, key.text, 0);
        Entry* found = 0;
        if (entries) {
            Entry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.text == key.text) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    bool find(const BSFixedString& key, Value& result) const {
        Entry* found = locate(key);
        bool present = found != 0;
        if (present)
            result = found->value;
        return present;
    }
};

struct JsonValue;
struct BinarySerializer;
struct PipboyValue {
    virtual ~PipboyValue();
    virtual void CleanDirtyToGame() = 0;
    virtual void Serialize(JsonValue*) = 0;
    virtual void SerializeChanges(BinarySerializer*, bool) = 0;
    virtual unsigned char GetType() = 0;
    virtual void changed() = 0;
    unsigned id;
    bool dirtyGame, dirtyCompanion;
    PipboyValue* parent;
};

template<class T>
struct PipboyScalar : PipboyValue {
    T value;
    void set(T replacement) {
        if (value != replacement) {
            value = replacement;
            changed();
        }
    }
};

struct PipboyObject : PipboyValue {
    PropertyIndex<PipboyValue*> fields;
    template<class T> T* get(const BSFixedString& name) const {
        PipboyValue* property = 0;
        fields.find(name, property);
        return static_cast<T*>(property);
    }
};
struct PipboyArray : PipboyValue { PipboyObject** items; };
struct RecordTest {
    virtual void slot0();
    virtual unsigned char test(void* keyword, unsigned flags);
};
struct PropertyRecord { unsigned char header[0x50]; RecordTest keywords; };
typedef int (*Evaluation)(PropertyRecord*);
struct PropertyUpdater {
    unsigned char header[0xe0];
    PropertyIndex<Evaluation> evaluators;
};
extern unsigned PipboyArray_GetSize(PipboyArray* array);
extern BSFixedString PipboyWorkshopData_WorkshopDataListKeySC, PipboyWorkshopData_TextKeySC, PipboyWorkshopData_RatingKeySC, PipboyWorkshopData_RaiderKeySC;
extern void* DAT_1459dd7f0;

void PipboyWorkshopData_UpdateWorkshopRatings(PropertyUpdater* updater, PipboyObject* root, PropertyRecord* record) {
    PipboyArray* list = root->get<PipboyArray>(PipboyWorkshopData_WorkshopDataListKeySC);
    unsigned count = PipboyArray_GetSize(list);
    int status = 0;
    for (unsigned i = 0; i < count; ++i) {
        PipboyObject* item = list->items[i];
        PipboyScalar<BSFixedString>* label = item->get<PipboyScalar<BSFixedString> >(PipboyWorkshopData_TextKeySC);
        BSFixedString key;
        BSFixedStringCS_ctor(&key, &label->value);
        Evaluation evaluate;
        bool found = updater->evaluators.find(key, evaluate);
        BSFixedStringCS_dtor(&key);
        if (found) {
            int result = evaluate(record);
            item->get<PipboyScalar<int> >(PipboyWorkshopData_RatingKeySC)->set(result);
            if (result < 0)
                status = -1;
        }
    }
    void* keyword = DAT_1459dd7f0;
    PipboyScalar<bool>* flag = root->get<PipboyScalar<bool> >(PipboyWorkshopData_RaiderKeySC);
    flag->set(record->keywords.test(keyword, 0) != 0);
    root->get<PipboyScalar<int> >(PipboyWorkshopData_RatingKeySC)->set(status);
}
}   // namespace f4m_140c48ed0

// @f4 0x140c496a0
// <lambda_78f199e7d859fbbc98e0b56ded045016>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c496b0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_78f199e7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c496b0

// @f4 0x140c49720
// <lambda_9bfbe82f709544efbdb36d18c5a43512>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c49730 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9bfbe82f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c49730

// @f4 0x140c497a0
// <lambda_c4c56977de5e98c5804f26d31156c927>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c497b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c4c56977_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c497b0

// @f4 0x140c49830
// <lambda_191ec8a0dd0b9561028cba1beea19bb2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c49840 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_191ec8a0_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c49840

// @f4 0x140c49850
// <lambda_191ec8a0dd0b9561028cba1beea19bb2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c49860 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_191ec8a0(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c49860

// @f4 0x140c498a0
// <lambda_b5fd417ac9939c1cea607445556319da>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c498b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c498b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c498b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c498b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140c498b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_b5fd417a_op_call(void* context, Entry140c498b0** item)
{
    EntryManager140c498b0* manager = DAT_1438ccfd0;
    Entry140c498b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c498b0

// @f4 0x140c498f0
// <lambda_b5fd417ac9939c1cea607445556319da>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c49900 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b5fd417a(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c49900

// @f4 0x140c49950
// <lambda_14c2fbea0957bfac1719ac443360b0d2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c49960 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_14c2fbea_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c49960

// @f4 0x140c499a0
// <lambda_14c2fbea0957bfac1719ac443360b0d2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c499b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_14c2fbea(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c499b0

// @f4 0x140c49a00
// BSCRC32::CRC<BSFixedStringCS>   bscrc32.h:107
namespace f4m_140c49a10 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c49a10

// @f4 0x140c49a20
// BSCRC32::CRC<BSFixedStringCS>   bscrc32.h:96
namespace f4m_140c49a30 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140c49a30

// @f4 0x140c49a40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapA   bstscattertable.h:342
namespace f4m_140c49a50 {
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
}   // namespace f4m_140c49a50

// @f4 0x140c49ab0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterT   bstscattertable.h:342
namespace f4m_140c49ac0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140c49ac0

// @f4 0x140c49b20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:342
namespace f4m_140c49b30 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140c49b30

// @f4 0x140c49b90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_140c49ba0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140c49ba0

// @f4 0x140c49d00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapA   bstscattertable.h:438
namespace f4m_140c49d10 {
// A pooled engine string of a second kind, one pointer wide; its copy routine (takes a reference on the pool entry)
// is not named in the symbol map, so it is bound by address.
struct PoolString_140c49d10;
PoolString_140c49d10* BSFixedStringCS_ctor(PoolString_140c49d10* a_this, const PoolString_140c49d10& a_other) throw();

struct PoolString_140c49d10
{
	PoolString_140c49d10(const PoolString_140c49d10& a_other) { BSFixedStringCS_ctor(this, a_other); }

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_140c49d10
{
	PoolString_140c49d10 m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_140c49d10* m_next;     // 10

	ScatterEntry_140c49d10(const PoolString_140c49d10& a_key, void* const& a_value, ScatterEntry_140c49d10* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_140c49d10* a_entry, ScatterEntry_140c49d10* a_next, const PoolString_140c49d10& a_key, void* const& a_value);

struct ScatterTable_140c49d10
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_140c49d10* m_eolPtr;   // 10

	ScatterEntry_140c49d10* BSTScatterTableKernel_GetNewEntry_2(ScatterEntry_140c49d10* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_140c49d10* Find(ScatterEntry_140c49d10* a_start, const PoolString_140c49d10& a_key) const
	{
		ScatterEntry_140c49d10* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_2(ScatterEntry_140c49d10* a_entries, unsigned int a_hash, const PoolString_140c49d10& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_140c49d10::BSTScatterTableKernel_SetAt_2(ScatterEntry_140c49d10* a_entries, unsigned int a_hash, const PoolString_140c49d10& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_140c49d10* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_140c49d10(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_140c49d10* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_140c49d10* freeEntry = BSTScatterTableKernel_GetNewEntry_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_140c49d10* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_140c49d10* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_140c49d10), entry, sizeof(ScatterEntry_140c49d10));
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
}   // namespace f4m_140c49d10

// @f4 0x140c49e70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterT   bstscattertable.h:438
namespace f4m_140c49e80 {
// A pooled engine string of a second kind, one pointer wide; its copy routine (takes a reference on the pool entry)
// is not named in the symbol map, so it is bound by address.
struct PoolString_140c49e80;
PoolString_140c49e80* BSFixedStringCS_ctor(PoolString_140c49e80* a_this, const PoolString_140c49e80& a_other) throw();

struct PoolString_140c49e80
{
	PoolString_140c49e80(const PoolString_140c49e80& a_other) { BSFixedStringCS_ctor(this, a_other); }

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_140c49e80
{
	PoolString_140c49e80 m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_140c49e80* m_next;     // 10

	ScatterEntry_140c49e80(const PoolString_140c49e80& a_key, void* const& a_value, ScatterEntry_140c49e80* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_140c49e80* a_entry, ScatterEntry_140c49e80* a_next, const PoolString_140c49e80& a_key, void* const& a_value);

struct ScatterTable_140c49e80
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_140c49e80* m_eolPtr;   // 10

	ScatterEntry_140c49e80* BSTScatterTableKernel_GetNewEntry_3(ScatterEntry_140c49e80* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_140c49e80* Find(ScatterEntry_140c49e80* a_start, const PoolString_140c49e80& a_key) const
	{
		ScatterEntry_140c49e80* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_3(ScatterEntry_140c49e80* a_entries, unsigned int a_hash, const PoolString_140c49e80& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_140c49e80::BSTScatterTableKernel_SetAt_3(ScatterEntry_140c49e80* a_entries, unsigned int a_hash, const PoolString_140c49e80& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_140c49e80* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_140c49e80(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_140c49e80* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_140c49e80* freeEntry = BSTScatterTableKernel_GetNewEntry_3(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_140c49e80* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_140c49e80* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_140c49e80), entry, sizeof(ScatterEntry_140c49e80));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_2(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_140c49e80

// @f4 0x140c49fe0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1058
namespace f4m_140c49ff0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140c49ff0

// @f4 0x140c4a070
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAll   bstscattertable.h:1058
namespace f4m_140c4a080 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_140c4a080

// @f4 0x140c4a100
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTab   bstscattertable.h:1058
namespace f4m_140c4a110 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_140c4a110

// @f4 0x140c4a3a0
// BSTScatterTableDefaultKVStorage<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &)>::BSTScatterTableDefaultKVStorage<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &)>   bstscattertable.h:1611
namespace f4m_140c4a3b0 {
void BSFixedStringCS_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedStringCS_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140c4a3b0

// @f4 0x140c4a3d0
// BSTScatterTableDefaultKVStorage<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &)>::BSTScatterTableDefaultKVStorage<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &)>   bstscattertable.h:1611
namespace f4m_140c4a3e0 {
void BSFixedStringCS_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedStringCS_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140c4a3e0

// @f4 0x140c4a420
// BSTScatterTableEntry<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableD   bstscattertable.h:70
namespace f4m_140c4a430 {
void BSFixedStringCS_ctor(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor(char* arg0, char* arg1, void* arg2, char* arg3)
{
    BSFixedStringCS_ctor(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_140c4a430

// @f4 0x140c4a460
// BSTScatterTableEntry<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &   bstscattertable.h:70
namespace f4m_140c4a470 {
void BSFixedStringCS_ctor(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_2(char* arg0, char* arg1, void* arg2, char* arg3)
{
    BSFixedStringCS_ctor(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_140c4a470

// @f4 0x140c4a570
// PipboyWorkshopData::`scalar deleting destructor'
namespace f4m_140c4a580 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyWorkshopData;

void PipboyWorkshopData_dtor(PipboyWorkshopData* object);  // PipboyWorkshopData's destructor

// src: RTTI (slot 0 of PipboyWorkshopData's vtable, .?AVPipboyWorkshopData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyWorkshopData* object, unsigned int flags)
{
    PipboyWorkshopData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c4a580

// @f4 0x140c4a5d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c4a5e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c4a5e0

// @f4 0x140c4a620
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c4a630 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c4a630

// @f4 0x140c4a670
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140c4a680 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c4a680

// @f4 0x140c4a770
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapA   bstscattertable.h:209
namespace f4m_140c4a780 {
struct Base_140c4a780
{
    uint64_t unk00;
};

void BSFixedStringCS_ctor(Base_140c4a780* base, void* source); // constructor

struct Object_140c4a780 : Base_140c4a780
{
    void* second; // 0x08
    void* first;  // 0x10
};

// Constructs an object in the given storage, when there is any.
void BSTScatterTableKernel_ConstructEntry(Object_140c4a780* storage, void* first, void* source, void* const& second)
{
    if (storage)
    {
        BSFixedStringCS_ctor(storage, source);
        storage->second = second;
        storage->first = first;
    }
}
}   // namespace f4m_140c4a780

// @f4 0x140c4a7c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterT   bstscattertable.h:209
namespace f4m_140c4a7d0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedStringCS_ctor(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_2(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedStringCS_ctor(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_140c4a7d0

// @f4 0x140c4a840
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:301
namespace f4m_140c4a850 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c4a850

// @f4 0x140c4a8a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapA   bstscattertable.h:301
namespace f4m_140c4a8b0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c4a8b0

// @f4 0x140c4a900
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterT   bstscattertable.h:301
namespace f4m_140c4a910 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c4a910

// @f4 0x140c4a960
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1133
namespace f4m_140c4a970 {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140c4a970
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140c4a970* next;
};

struct HashMap_140c4a970
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140c4a970* sentinel;
    uint64_t unk18;
    HashMapEntry_140c4a970* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_140c4a970* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry_140c4a970* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140c4a970* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140c4a970

// @f4 0x140c4a9f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAll   bstscattertable.h:1133
namespace f4m_140c4aa00 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c4aa00
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c4aa00* next;
};

struct HashMap_140c4aa00
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c4aa00* sentinel;
    uint64_t unk18;
    HashEntry_140c4aa00* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_140c4aa00* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_140c4aa00* found = nullptr;
    if (map->entries) {
        HashEntry_140c4aa00* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140c4aa00

// @f4 0x140c4aa90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTab   bstscattertable.h:1133
namespace f4m_140c4aaa0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c4aaa0
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c4aaa0* next;
};

struct HashMap_140c4aaa0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c4aaa0* sentinel;
    uint64_t unk18;
    HashEntry_140c4aaa0* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(HashMap_140c4aaa0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_140c4aaa0* found = nullptr;
    if (map->entries) {
        HashEntry_140c4aaa0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140c4aaa0

// @f4 0x140c4ab30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_140c4ab40 {
// BSTScatterTableEntry<uint, PipboyObject*>: one slot of the hash table.
struct UintPipboyObjectEntry {
    uint32_t key;
    void* value;
    UintPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys uint and values PipboyObject*: the counts of a hash table.
struct UintPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintPipboyObjectEntry* GetNewEntry(UintPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintPipboyObjectEntry* UintPipboyObjectEntryKernel::GetNewEntry(UintPipboyObjectEntry* entries)
{
    UintPipboyObjectEntry* entry = nullptr;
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
}   // namespace f4m_140c4ab40

// @f4 0x140c4ab90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapA   bstscattertable.h:236
namespace f4m_140c4aba0 {
// BSTScatterTableEntry<BSFixedStringCS, int_(*)(TESObjectREFR&)>: one slot of the hash table.
struct BSFixedStringCSInt_TESObjectREFREntry {
    void* key;
    void* value;
    BSFixedStringCSInt_TESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values int_(*)(TESObjectREFR&): the counts of a hash table.
struct BSFixedStringCSInt_TESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSInt_TESObjectREFREntry* BSTScatterTableKernel(BSFixedStringCSInt_TESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCSInt_TESObjectREFREntry* BSFixedStringCSInt_TESObjectREFREntryKernel::BSTScatterTableKernel(BSFixedStringCSInt_TESObjectREFREntry* entries)
{
    BSFixedStringCSInt_TESObjectREFREntry* entry = nullptr;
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
}   // namespace f4m_140c4aba0

// @f4 0x140c4abf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterT   bstscattertable.h:236
namespace f4m_140c4ac00 {
// BSTScatterTableEntry<BSFixedStringCS, uint_(*)(TESObjectREFR&)>: one slot of the hash table.
struct BSFixedStringCSUint_TESObjectREFREntry {
    void* key;
    void* value;
    BSFixedStringCSUint_TESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values uint_(*)(TESObjectREFR&): the counts of a hash table.
struct BSFixedStringCSUint_TESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSUint_TESObjectREFREntry* BSTScatterTableKernel(BSFixedStringCSUint_TESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCSUint_TESObjectREFREntry* BSFixedStringCSUint_TESObjectREFREntryKernel::BSTScatterTableKernel(BSFixedStringCSUint_TESObjectREFREntry* entries)
{
    BSFixedStringCSUint_TESObjectREFREntry* entry = nullptr;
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
}   // namespace f4m_140c4ac00

// @f4 0x140c4ac50
// BSTScatterTableDefaultHashPolicy<BSFixedStringCS>::Hash   bstscattertable.h:1634
namespace f4m_140c4ac60 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140c4ac60

// @f4 0x140c4adf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:916
namespace f4m_140c4ae00 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140c4ae00
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_140c4ae00* next;
};

struct Table_FUN_140c4ae00
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c4ae00* entries;
};

void BSTScatterTableKernel_SetAt_4(Table_FUN_140c4ae00* table, Entry_FUN_140c4ae00* entries, unsigned int hash, Entry_FUN_140c4ae00* source);

void BSTScatterTableBase_Rehash(Table_FUN_140c4ae00* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c4ae00* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c4ae00* entries = (Entry_FUN_140c4ae00*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c4ae00), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c4ae00* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c4ae00

// @f4 0x140c4af00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAll   bstscattertable.h:916
namespace f4m_140c4af10 {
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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_5(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_5(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c4af10

// @f4 0x140c4b010
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTab   bstscattertable.h:916
namespace f4m_140c4b020 {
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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_6(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_6(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c4b020

// @f4 0x140c4b150
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_140c4b160 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140c4b160

// @f4 0x140c4b2a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapA   bstscattertable.h:370
namespace f4m_140c4b2b0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_5(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_5(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_2(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c4b2b0

// @f4 0x140c4b3f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterT   bstscattertable.h:370
namespace f4m_140c4b400 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_6(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_3(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_6(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_3(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c4b400

// @f4 0x140c4b540
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,PipboyObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1077
namespace f4m_140c4b550 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c4b550
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140c4b550* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140c4b550* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_140c4b550* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140c4b550

// @f4 0x140c4b5d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAll   bstscattertable.h:1077
namespace f4m_140c4b5e0 {
struct HashMap_140c4b5e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140c4b5e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140c4b5e0* map);

void BSTScatterTableBase_SetAtImpl_5(HashMap_140c4b5e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140c4b5e0

// @f4 0x140c4b660
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,unsigned int (__cdecl*)(TESObjectREFR const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTab   bstscattertable.h:1077
namespace f4m_140c4b670 {
struct HashMap_140c4b670
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_140c4b670* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_140c4b670* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_140c4b670* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_140c4b670

// @f4 0x142a93b30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a93b40 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a93b40

// @f4 0x142a93b60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a93b70 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a93b70

// @f4 0x142a93b70
// `dynamic initializer for 'PipboyWorkshopData::MapMarkerIDKeySC''   pipboyworkshopdata.cpp:19
namespace f4m_142a93b80 {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_MapMarkerIDKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_MapMarkerIDKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMapMarkerIDFixedString()
{
    BSFixedString_ctor(&PipboyWorkshopData_MapMarkerIDKeySC, "mapMarkerID");
    atexit_f(destroy_MapMarkerIDKeySC);
}
}   // namespace f4m_142a93b80

// @f4 0x142a93bd0
// `dynamic initializer for 'PipboyWorkshopData::OwnedKeySC''   pipboyworkshopdata.cpp:21
namespace f4m_142a93be0 {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_OwnedKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_OwnedKeySC();

// src: The initializer's string literal supplies the name.
void InitializeOwnedFixedString()
{
    BSFixedString_ctor(&PipboyWorkshopData_OwnedKeySC, "owned");
    atexit_f(destroy_OwnedKeySC);
}
}   // namespace f4m_142a93be0

// @f4 0x142a93c00
// `dynamic initializer for 'PipboyWorkshopData::RaiderKeySC''   pipboyworkshopdata.cpp:18
namespace f4m_142a93c10 {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_RaiderKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_RaiderKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRaiderFixedString()
{
    BSFixedString_ctor(&PipboyWorkshopData_RaiderKeySC, "raider");
    atexit_f(destroy_RaiderKeySC);
}
}   // namespace f4m_142a93c10

// @f4 0x142a93c30
// `dynamic initializer for 'PipboyWorkshopData::RatingKeySC''   pipboyworkshopdata.cpp:17
namespace f4m_142a93c40 {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_RatingKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_RatingKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRatingFixedString()
{
    BSFixedString_ctor(&PipboyWorkshopData_RatingKeySC, "rating");
    atexit_f(destroy_RatingKeySC);
}
}   // namespace f4m_142a93c40

// @f4 0x142a93c60
// `dynamic initializer for 'PipboyWorkshopData::TextKeySC''   pipboyworkshopdata.cpp:15
namespace f4m_142a93c70 {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_TextKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_TextKeySC();
extern int atexit_f(void (*cleanup)());

void init_TextKeySC()
{
    BSFixedString_ctor(&PipboyWorkshopData_TextKeySC, "text");
    atexit_f(destroy_TextKeySC);
}
}   // namespace f4m_142a93c70

// @f4 0x142a93c90
// `dynamic initializer for 'PipboyWorkshopData::ValueKeySC''   pipboyworkshopdata.cpp:16
namespace f4m_142a93ca0 {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_ValueKeySC;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_ValueKeySC();
extern int atexit_f(void (*cleanup)());

void init_ValueKeySC()
{
    BSFixedString_ctor(&PipboyWorkshopData_ValueKeySC, "value");
    atexit_f(destroy_ValueKeySC);
}
}   // namespace f4m_142a93ca0

// @f4 0x142a93cc0
// `dynamic initializer for 'PipboyWorkshopData::WorkshopDataListKeySC''   pipboyworkshopdata.cpp:20
namespace f4m_142a93cd0 {
class BSFixedString;

extern BSFixedString PipboyWorkshopData_WorkshopDataListKeySC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_WorkshopDataListKeySC();

// src: The initializer's string literal supplies the name.
void InitializeWorkshopDataFixedString()
{
    BSFixedString_ctor(&PipboyWorkshopData_WorkshopDataListKeySC, "workshopData");
    atexit_f(destroy_WorkshopDataListKeySC);
}
}   // namespace f4m_142a93cd0

// @f4 0x142a93cf0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a93d00 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a93d00

// @f4 0x142a93d10
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a93d20 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a93d20

// @f4 0x142a93d30
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a93d40 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a93d40

// @f4 0x142a93d40
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a93d50 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a93d50

// @f4 0x142a93d60
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a93d70 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a93d70

// @f4 0x142a93d80
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a93d90 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a93d90

// @f4 0x142a93da0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a93db0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a93db0

// @f4 0x142a93dc0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a93dd0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69df4;
extern float DAT_145a69df8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a69df4 = fBS2HkScaleSC_f;
	DAT_145a69df8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a93dd0

// @f4 0x142a93df0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a93e00 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69de4;
extern float DAT_145a69de8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69de4 = fHk2BSScaleSC;
	DAT_145a69de8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a93e00

// @f4 0x142bd4510
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4520 {
struct ReferenceObject
{
    virtual ~ReferenceObject();
    virtual void DeleteThis();
    volatile long references;
};

struct ReferenceEntry
{
    ReferenceObject* object;
    uint64_t entryState;
};

extern ReferenceEntry DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int32_t index = 0x1fffff;
    ReferenceEntry* cursor = DAT_1438cd038 + 0x200000;
    do
    {
        ReferenceObject* object = (--cursor)->object;
        if (object && (_InterlockedDecrement(&object->references) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
    while (--index >= 0);
}
}   // namespace f4m_142bd4520

// @f4 0x142bd4570
// `dynamic atexit destructor for 'PipboyWorkshopData::MapMarkerIDKeySC''
namespace f4m_142bd4580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_MapMarkerIDKeySC;
void BSFixedString_dtor(void *object);

void destroy_MapMarkerIDKeySC() { BSFixedString_dtor(&PipboyWorkshopData_MapMarkerIDKeySC); }
}   // namespace f4m_142bd4580

// @f4 0x142bd45b0
// `dynamic atexit destructor for 'PipboyWorkshopData::OwnedKeySC''
namespace f4m_142bd45c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_OwnedKeySC;
void BSFixedString_dtor(void *object);

void destroy_OwnedKeySC() { BSFixedString_dtor(&PipboyWorkshopData_OwnedKeySC); }
}   // namespace f4m_142bd45c0

// @f4 0x142bd45c0
// `dynamic atexit destructor for 'PipboyWorkshopData::RaiderKeySC''
namespace f4m_142bd45d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_RaiderKeySC;
void BSFixedString_dtor(void *object);

void destroy_RaiderKeySC() { BSFixedString_dtor(&PipboyWorkshopData_RaiderKeySC); }
}   // namespace f4m_142bd45d0

// @f4 0x142bd45d0
// `dynamic atexit destructor for 'PipboyWorkshopData::RatingKeySC''
namespace f4m_142bd45e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_RatingKeySC;
void BSFixedString_dtor(void *object);

void destroy_RatingKeySC() { BSFixedString_dtor(&PipboyWorkshopData_RatingKeySC); }
}   // namespace f4m_142bd45e0

// @f4 0x142bd45e0
// `dynamic atexit destructor for 'PipboyWorkshopData::TextKeySC''
namespace f4m_142bd45f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_TextKeySC;
void BSFixedString_dtor(void *object);

void destroy_TextKeySC() { BSFixedString_dtor(&PipboyWorkshopData_TextKeySC); }
}   // namespace f4m_142bd45f0

// @f4 0x142bd45f0
// `dynamic atexit destructor for 'PipboyWorkshopData::ValueKeySC''
namespace f4m_142bd4600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_ValueKeySC;
void BSFixedString_dtor(void *object);

void destroy_ValueKeySC() { BSFixedString_dtor(&PipboyWorkshopData_ValueKeySC); }
}   // namespace f4m_142bd4600

// @f4 0x142bd4600
// `dynamic atexit destructor for 'PipboyWorkshopData::WorkshopDataListKeySC''
namespace f4m_142bd4610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyWorkshopData_WorkshopDataListKeySC;
void BSFixedString_dtor(void *object);

void destroy_WorkshopDataListKeySC() { BSFixedString_dtor(&PipboyWorkshopData_WorkshopDataListKeySC); }
}   // namespace f4m_142bd4610
