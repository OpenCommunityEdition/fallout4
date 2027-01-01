#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <intrin.h>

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
