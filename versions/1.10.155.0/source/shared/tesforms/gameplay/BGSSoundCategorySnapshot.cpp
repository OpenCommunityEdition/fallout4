#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x1402d8de0
// BGSSoundCategorySnapshot::BGSSoundCategorySnapshot   bgssoundcategorysnapshot.cpp:29
namespace f4m_1402d8df0 {
class BGSSoundCategory;
class TESFile;
class TESFileArray;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

struct TESFileContainer {
    const TESFileArray* files;
};

class TESForm : public BaseFormComponent {
public:
    TESForm();
    virtual ~TESForm();
    virtual bool Load(TESFile* file);
    virtual void InitItemImpl();

protected:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage>* endEntry)
        : BSTDefaultScatterTable<Key, Value>(endEntry) {}
};

class BGSSoundCategorySnapshot : public TESForm {
public:
    BGSSoundCategorySnapshot();
    virtual ~BGSSoundCategorySnapshot();
    virtual bool Load(TESFile* file);
    virtual void InitItemImpl();

private:
    enum { FORM_TYPE = 0x98 };
    BSTHashMap<BGSSoundCategory*, float> categoryMult;
    uint8_t priority;
};

extern "C" const BSTScatterTableEntry<BGSSoundCategory*, float, BSTScatterTableDefaultKVStorage> DAT_1436e0f78;

// src: PC_PDB_2019 0x1402d8df0
BGSSoundCategorySnapshot::BGSSoundCategorySnapshot() : categoryMult(&DAT_1436e0f78), priority(50) {
    static_assert(sizeof(BGSSoundCategorySnapshot) == 0x58, "sound category snapshot layout");
    cFormType = FORM_TYPE;
}
}   // namespace f4m_1402d8df0

// @f4 0x1402d8e30
// BGSSoundCategorySnapshot::BGSSoundCategorySnapshot   bgssoundcategorysnapshot.cpp:39
namespace f4m_1402d8e40 {
extern char DAT_142c6d6d8;
extern char DAT_1436e0f78;

void TESForm_ctor(void* object);

struct Snap {
    void* vtable;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    short unk18;
    unsigned char unk1a;
    char unk1b;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    void* unk38;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    volatile unsigned char unk50;
};

// Initializes a sound category snapshot from a byte value.
Snap* BGSSoundCategorySnapshot_ctor(Snap* obj, unsigned char value) {
    TESForm_ctor(obj);
    obj->vtable = &DAT_142c6d6d8;
    obj->unk2c = 0;
    obj->unk30 = 0;
    obj->unk38 = &DAT_1436e0f78;
    obj->unk34 = 0;
    obj->unk48 = 0;
    obj->unk4c = 0;
    unsigned char* flag = &obj->unk1a;
    unsigned char clamped = value > 100 ? 100 : value;
    *flag = 0x98;
    obj->unk50 = clamped;
    return obj;
}
}   // namespace f4m_1402d8e40

// @f4 0x1402d8e90
// BGSSoundCategorySnapshot::~BGSSoundCategorySnapshot   bgssoundcategorysnapshot.cpp:49
namespace f4m_1402d8ea0 {
extern const void* const DAT_142c6d6d8[];
extern void BSTScatterTableBase_dtor(void*);
extern void TESForm_dtor(void*);

// src: REASONED uses the class dispatch identified by RTTI, then destroys the member and base in order.
void DestroyBGSSoundCategorySnapshot(uint8_t* object) {
    *reinterpret_cast<const void* const**>(object) = DAT_142c6d6d8;
    BSTScatterTableBase_dtor(object + 0x28);
    TESForm_dtor(object);
}
}   // namespace f4m_1402d8ea0

// @f4 0x1402d8ec0
// BGSSoundCategorySnapshot::GetCategoryMult   bgssoundcategorysnapshot.cpp:141
namespace f4m_1402d8ed0 {
// src: RTTI (class key)
class BGSSoundCategory;

// The value returned when the snapshot has no entry.  src: reasoned (a constant the game keeps in its data)
extern const float DAT_142c48d60;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the sound-category-to-multiplier hash table.  src: reasoned (key, value, next: 24 bytes)
struct CategoryMultEntry {
    const BGSSoundCategory* key;
    float value;
    CategoryMultEntry* next;
};

// A hash table from sound category to multiplier.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct CategoryMultMap {
    CategoryMultEntry* Find(const BGSSoundCategory* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        CategoryMultEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    CategoryMultEntry* sentinel;
    uint64_t pad20;
    CategoryMultEntry* entries;
};

// A saved set of sound category volumes.  src: RTTI
class BGSSoundCategorySnapshot {
public:
    float GetCategoryMult(BGSSoundCategory* category) const;

    uint8_t pad000[0x20];
    CategoryMultMap categoryMults;  // src: reasoned (the table at +0x20)
};

// The volume multiplier this snapshot gives a sound category, or the default.  src: modding community (Buffout 4 PDB)
float BGSSoundCategorySnapshot::GetCategoryMult(BGSSoundCategory* category) const
{
    float result = DAT_142c48d60;
    CategoryMultEntry* entry = categoryMults.Find(category);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1402d8ed0

// @f4 0x1402d9320
// BGSSoundCategorySnapshot::InitItemImpl   bgssoundcategorysnapshot.cpp:112
namespace f4m_1402d9330 {
struct BGSSoundCategory;

struct SoundCategoryEntry {
  BGSSoundCategory* key;
  float value;
  SoundCategoryEntry* next;
};

template <typename T>
inline void SwapValue(T& x, T& y) {
  T tmp = x;
  x = y;
  y = tmp;
}

struct SoundCategoryTable {
  uint32_t field00;
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t freeList;
  uint64_t eolPtr;
  uint64_t allocatorField;
  SoundCategoryEntry* entries;
};

struct SoundCategoryMapHeader {
  uint64_t pad00;
};

struct SoundCategoryMap : SoundCategoryMapHeader, SoundCategoryTable {
  void Swap(SoundCategoryMap* other) {
    SoundCategoryTable* a = this;
    SoundCategoryTable* b = other;
    SwapValue(a->capacity, b->capacity);
    SwapValue(a->freeCount, b->freeCount);
    SwapValue(a->freeList, b->freeList);
    SwapValue(a->eolPtr, b->eolPtr);
    SwapValue(a->entries, b->entries);
  }

};

struct BGSSoundCategorySnapshot;

struct InitItemLambda {
  BGSSoundCategorySnapshot* self;
  uint32_t* itemID;
  SoundCategoryMap* initMap;
};

struct BGSSoundCategorySnapshot {
  char pad00[8];
  uint32_t formFlags;
  char pad14[0xC];
  SoundCategoryMap CategoryMultM;
  virtual void InitItemImpl();
};

// Callees by address (placeholder names).
void BSTScatterTableBase_ctor(SoundCategoryTable* table, uint32_t initialCapacity) throw();
void BSTScatterTableBase_dtor(SoundCategoryTable* table) throw();
uint32_t lambda_98ab8720_op_call(InitItemLambda* fn, BGSSoundCategory* category, float multiplier) throw();
void TESForm_SetInitialized(BGSSoundCategorySnapshot* form, bool set) throw();

// src: PC_PDB_2019 0x1402d9330
void BGSSoundCategorySnapshot::InitItemImpl() {
  bool done = ((formFlags >> 3) & 1) != 0;
  if (done)
    return;
  uint32_t uitempID = 0;
  SoundCategoryMap initMap;
  BSTScatterTableBase_ctor(&initMap, CategoryMultM.capacity - CategoryMultM.freeCount);
  InitItemLambda fn = {this, &uitempID, &initMap};
  SoundCategoryEntry* it = 0;
  SoundCategoryEntry* last = 0;
  if (CategoryMultM.entries) {
    last = CategoryMultM.entries + CategoryMultM.capacity;
    it = CategoryMultM.entries;
    for (;;) {
      bool stop = it >= last || it->next;
      if (stop)
        break;
      ++it;
    }
  }
  SoundCategoryEntry* end;
  if (CategoryMultM.entries)
    end = CategoryMultM.entries + CategoryMultM.capacity;
  else
    end = 0;
  uint32_t keepGoing = 1;
  while (it != end && keepGoing == 1) {
    keepGoing = lambda_98ab8720_op_call(&fn, it->key, it->value);
    do { ++it; } while (it < last && !it->next);
  }
  CategoryMultM.Swap(&initMap);
  TESForm_SetInitialized(this, true);
  BSTScatterTableBase_dtor(&initMap);
}
}   // namespace f4m_1402d9330

// @f4 0x1402d94a0
// BGSSoundCategorySnapshot::ClearData   bgssoundcategorysnapshot.cpp:133
namespace f4m_1402d94b0 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_1402d94b0
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    MapEntry_1402d94b0* next;       // 0x10
};

// src: reasoned name
struct HashMap_1402d94b0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1402d94b0* buckets;    // 0x20
};

// The object that embeds the table.  src: reasoned name
struct TableOwner_1402d94b0
{
    uint64_t unk00;                 // 0x00
    uint64_t unk08;                 // 0x08
    uint64_t unk10;                 // 0x10
    uint64_t unk18;                 // 0x18
    uint64_t unk20;                 // 0x20
    HashMap_1402d94b0 table;        // 0x28
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor(MapEntry_1402d94b0* entry, uint64_t* value);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

void BGSSoundCategorySnapshot_ClearData(TableOwner_1402d94b0* owner)
{
    MapEntry_1402d94b0* entry = owner->table.buckets;
    if (entry != 0) {
        uint32_t remaining = owner->table.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = owner->table.buckets;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
        owner->table.count = 0;
        owner->table.unk08 = 0;
        owner->table.buckets = 0;
        owner->table.unk0c = 0;
    } else {
        owner->table.count = 0;
        owner->table.unk08 = 0;
        owner->table.unk0c = 0;
    }
}
}   // namespace f4m_1402d94b0

// @f4 0x1402d9640
// <lambda_98ab87200f8649546c6d225ac662a3d2>::operator()   bgssoundcategorysnapshot.cpp:118
namespace f4m_1402d9650 {
class TESFile;
class TESForm;
class BGSSoundCategory;

TESFile* TESForm_GetFile(TESForm* form, int index);
void TESForm_AddCompileIndex(uint32_t* formId, TESFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);
void* RTDynamicCast(void* object, int offset, void* fromRtti, void* toRtti, int isReference);
void BSCRC32_GenerateCRC(uint32_t* crc, uint64_t data, uint32_t seed);
bool BSTScatterTableKernel_SetAt(void* table, void* entries, uint32_t hash, uint64_t* key, float* value, uint16_t* result);
void BSTScatterTableBase_Rehash(void* table);

extern "C" char DAT_1436cb140;
extern "C" char DAT_1436d14d8;

struct Table_1402d9650
{
    char pad00[0x20];
    void* entries;
};

struct Context_1402d9650
{
    char pad00[8];
    Table_1402d9650 table;
};

struct Binding_1402d9650
{
    TESForm* form;
    uint32_t* idOut;
    Context_1402d9650* context;

    int lambda_98ab8720_op_call(uint64_t value, float amount);
};

// src: PC_PDB_2019 0x1402d9650
int Binding_1402d9650::lambda_98ab8720_op_call(uint64_t value, float amount)
{
    TESForm* owner = form;
    uint32_t* id = idOut;
    BGSSoundCategory* category = (BGSSoundCategory*)value;
    uint32_t formId = (uint32_t)value;
    *id = formId;
    if (formId != 0 && owner)
    {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        category = (BGSSoundCategory*)RTDynamicCast(
            TESForm_GetFormByNumericID(*id), 0, &DAT_1436cb140, &DAT_1436d14d8, 0);
        value = (uint64_t)category;
        if (!category)
            return 1;
    }
    Table_1402d9650* table = &context->table;
    uint16_t result;
    uint32_t hashValue;
    BSCRC32_GenerateCRC(&hashValue, (uint64_t)category, 0);
    uint32_t hash = hashValue;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hash, &value, &amount, &result))
    {
        do
        {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, &value, &amount, &result));
    }
    return 1;
}
}   // namespace f4m_1402d9650

// @f4 0x1402d9770
// BSCRC32::CRC<BGSSoundCategory *>   bscrc32.h:107
namespace f4m_1402d9780 {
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
}   // namespace f4m_1402d9780

// @f4 0x1402d9790
// BSCRC32::CRC<BGSSoundCategory *>   bscrc32.h:96
namespace f4m_1402d97a0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_1402d97a0

// @f4 0x1402d97c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1505
namespace f4m_1402d97d0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A sound category.  src: RTTI
class BGSSoundCategory;

// A hash table: sound categories to volumes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CategoryTable {
public:
    struct Entry {
        BGSSoundCategory* key;
        float value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_98ab87200f8649546c6d225ac662a3d2_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_98ab87200f8649546c6d225ac662a3d2_: the work done on each category (its type has no name in C++).
struct Work98ab8720 {
    // _lambda_98ab87200f8649546c6d225ac662a3d2_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_98ab8720_op_call(BGSSoundCategory* key, float value);

    BSContainer::ForEachResult operator()(BGSSoundCategory*& key, float& value) { return lambda_98ab8720_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void CategoryTable::BSTScatterTableBase_ForEachImpl<Work98ab8720>(Work98ab8720& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1402d97d0

// @f4 0x1402d98c0
// TESFile::GetChunkDataStructStream<BGSSoundCategorySnapshot::CategoryMapTESFileHelper>   tesfile.h:638
namespace f4m_1402d98d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ChunkBuffer_1402dc5e0
{
    void* ptr;          // 0x00
    uint32_t count;     // 0x08
    uint8_t* data;      // 0x10: read cursor
    uint16_t id;        // 0x18

    template <class T>
    void Read(T* out)
    {
        for (uint32_t i = 0; i < sizeof(T); ++i)
            reinterpret_cast<uint8_t*>(out)[i] = *data++;
    }
};

ChunkBuffer_1402dc5e0* BSStreamer_ScrapAllocator_Allocate(ChunkBuffer_1402dc5e0* self) throw();
void BSStreamer_ScrapAllocator_Free(ChunkBuffer_1402dc5e0* self) throw();

class BGSSoundKeywordMapping
{
public:
    struct ReverbMapTESFileHelper
    {
        uint32_t uiReverbClass;
        uint32_t uiDescriptorFormID;
    };
};

class TESFile
{
public:
    bool GetChunkData(void* buffer, uint32_t size) throw();

    template <class T>
    bool GetChunkDataStructStream_1402d98d0(T& aStruct);

    char pad00[0x2b0];
    uint16_t id;            // 0x2b0
    uint16_t pad2b2[3];
    uint32_t chunkSize;     // 0x2b8
};

// src: PC_PDB_2019 0x1402d98d0
template <class T>
bool TESFile::GetChunkDataStructStream_1402d98d0(T& aStruct)
{
    ChunkBuffer_1402dc5e0 buffer;
    buffer.count = chunkSize;
    BSStreamer_ScrapAllocator_Allocate(&buffer);
    buffer.data = static_cast<uint8_t*>(buffer.ptr);
    buffer.id = id;
    bool ok = GetChunkData(buffer.ptr, buffer.count);
    if (ok) {
        buffer.Read(&aStruct.uiReverbClass);
        buffer.Read(&aStruct.uiDescriptorFormID);
    }
    BSStreamer_ScrapAllocator_Free(&buffer);
    return ok;
}

template bool TESFile::GetChunkDataStructStream_1402d98d0<BGSSoundKeywordMapping::ReverbMapTESFileHelper>(BGSSoundKeywordMapping::ReverbMapTESFileHelper&);
}   // namespace f4m_1402d98d0

// @f4 0x1402d99b0
// TESForm::InitItemTT<BGSSoundCategory,TESForm::DefaultFormIDResolver<BGSSoundCategory> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSSoundCategory_DEFINED")
namespace f4m_1402d99c0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSSoundCategory_DEFINED
#define F4_FORM_REFERENCE_BGSSoundCategory_DEFINED
class BGSSoundCategory : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSSoundCategory>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSSoundCategory*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402d99c0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSSoundCategory_DEFINED")

// @f4 0x1402d9a30
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:962
namespace f4m_1402d9a40 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct HashEntry
{
    void* key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

typedef void (*DestroyEntry)(void** key, void** value);

void BSTScatterTableBase_KillTable(HashTable* table, DestroyEntry destroyEntry, bool freeStorage)
{
    HashEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                destroyEntry(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeStorage)
        {
            HashEntry* storage = table->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeCursor = table->capacity;
}
}   // namespace f4m_1402d9a40

// @f4 0x1402d9af0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:438
namespace f4m_1402d9b00 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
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
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1402d9b00

// @f4 0x1402d9c60
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1058
namespace f4m_1402d9c70 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1402d9c70

// @f4 0x1402d9d00
// BSTDefaultScatterTable<BGSSoundCategory *,float>::BSTDefaultScatterTable<BGSSoundCategory *,float>   bstscattertable.h:1679
namespace f4m_1402d9d10 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1402d9d10

// @f4 0x1402d9d40
// BSTHashMap<BGSSoundCategory *,float,BSTDefaultScatterTable>::BSTHashMap<BGSSoundCategory *,float,BSTDefaultScatterTable>   bsthashmap.h:455
namespace f4m_1402d9d50 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1402d9d50

// @f4 0x1402d9d80
// BSTHashMapBase<BSTHashMapTraits<BGSSoundCategory *,float,BSTDefaultScatterTable<BGSSoundCategory *,float> > >::BSTHashMapBase<BSTHashMapTraits<BGSSoundCategory *,float,BSTDefaultScatterTable<BGSSoundC   bsthashmap.h:153
namespace f4m_1402d9d90 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1402d9d90

// @f4 0x1402d9dc0
// BSTScatterTable<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<BGSSoundCategory *,float,BSTScatterTableDefau   bstscattertable.h:1593
namespace f4m_1402d9dd0 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1402d9dd0

// @f4 0x1402d9e00
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1012
namespace f4m_1402d9e10 {
extern char DAT_1436e0f78;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436e0f78;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_1402d9e10

// @f4 0x1402d9fc0
// ConcreteFormFactory<BGSSoundCategorySnapshot,152>::ConcreteFormFactory<BGSSoundCategorySnapshot,152>   tesform.h:206
namespace f4m_1402d9fd0 {
class TESForm;
class BGSSoundCategorySnapshot;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(152, this);
}
}   // namespace f4m_1402d9fd0

// @f4 0x1402d9ff0
// ConcreteObjectFormFactory<BGSSoundCategorySnapshot,152,121,8>::ConcreteObjectFormFactory<BGSSoundCategorySnapshot,152,121,8>   tesform.h:231
namespace f4m_1402da000 {
// ConcreteObjectFormFactory_ctor: constructs a ConcreteObjectFormFactory<BGSSoundCategorySnapshot, 152, 121, 8>.
// The constructor stores the form-creation input at +8, installs the ConcreteFormFactory base
// vftable, registers the factory in the global form-type table through IFormFactory_RegisterFormFactory(0x98, this),
// and finally installs the ConcreteObjectFormFactory vftable.
// src: RTTI - the executable's vftable symbols name the class and its arguments.

class BGSSoundCategorySnapshot;

void IFormFactory_RegisterFormFactory(unsigned char formType, void* factory);  // registers a factory by form-type id

template <class T, unsigned char formType>
class ConcreteFormFactory
{
public:
    void* unk08;  // form-creation input
    ConcreteFormFactory(void* a) : unk08(a) { IFormFactory_RegisterFormFactory(formType, this); }
    virtual void vm00();
};

template <class T, unsigned char formType, unsigned char unkA, unsigned char unkB>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, formType>
{
public:
    ConcreteObjectFormFactory(void* a) : ConcreteFormFactory<T, formType>(a) {}
    virtual void vm00();
};

ConcreteObjectFormFactory<BGSSoundCategorySnapshot, 152, 121, 8> ConcreteObjectFormFactory_ctor(void* handler)
{
    return ConcreteObjectFormFactory<BGSSoundCategorySnapshot, 152, 121, 8>(handler);
}
}   // namespace f4m_1402da000

// @f4 0x1402da0a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1024
namespace f4m_1402da0b0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1402da0b0

// @f4 0x1402da1a0
// ConcreteFormFactory<BGSSoundCategorySnapshot,152>::~ConcreteFormFactory<BGSSoundCategorySnapshot,152>   tesform.h:207
namespace f4m_1402da1b0 {
class TESForm;
class BGSSoundCategorySnapshot;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(152);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402da1b0

// @f4 0x1402da250
// TESForm::DefaultFormIDResolver<BGSSoundCategory>::operator()   tesform.h:1147
namespace f4m_1402da260 {
// src: RTTI
class BGSSoundCategory : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSSoundCategory.
BGSSoundCategory* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSSoundCategory*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1402da260

// @f4 0x1402da280
// BSTScatterTableEntry<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402da290 {
struct Obj { uint8_t unknown0[0x10]; void* f10; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);

// Clears the slot and optionally returns the object to the cache.
Obj* BSTScatterTableEntry_scalar_deleting_destructor(Obj* self, int flag)
{
    self->f10 = 0;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1402da290

// @f4 0x1402da2d0
// ConcreteFormFactory<BGSSoundCategorySnapshot,152>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402da2e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundCategorySnapshot;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSSoundCategorySnapshot, 152>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSSoundCategorySnapshot, 152>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402da2e0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402da340
// ConcreteObjectFormFactory<BGSSoundCategorySnapshot,152,121,8>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402da350 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundCategorySnapshot;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSSoundCategorySnapshot, 152>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSSoundCategorySnapshot, 152>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402da350
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402da3b0
// BGSSoundCategorySnapshot::`scalar deleting destructor'
namespace f4m_1402da3c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c6d6d8[];
void BSTScatterTableBase_dtor(void* ptr);
void TESForm_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BGSSoundCategorySnapshot_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142c6d6d8;
    BSTScatterTableBase_dtor(reinterpret_cast<uint8_t*>(self) + 40);
    TESForm_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1402da3c0

// @f4 0x1402da420
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1402da430 {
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

// BSTScatterTableEntry<BGSSoundCategory*, float>: one slot of the hash table.
struct BGSSoundCategoryFloatEntry {
    void* key;
    float value;
    BGSSoundCategoryFloatEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory*, float>>
struct BGSSoundCategoryFloatEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSSoundCategoryFloatEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BGSSoundCategoryFloatEntry), 0, false);
}
}   // namespace f4m_1402da430

// @f4 0x1402da500
// ConcreteFormFactory<BGSSoundCategorySnapshot,152>::Create   tesform.h:210
namespace f4m_1402da510 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

extern const unsigned char DAT_1436e0f78[];

template<class Key, class Value>
class BSTHashMap {
    struct Entry;
    unsigned char reserved[12];
    unsigned capacity;
    unsigned freeCount;
    unsigned good;
    const Entry* sentinel;
    struct HeapAllocator {
        size_t reserved;
        Entry* entries;
        HeapAllocator() : entries(0) {}
    } allocator;
public:
    BSTHashMap() : capacity(0), freeCount(0), good(0),
        sentinel(reinterpret_cast<const Entry*>(DAT_1436e0f78)) {}
};

class BGSSoundCategory;
class BGSSoundCategorySnapshot : public TESForm {
    BSTHashMap<BGSSoundCategory*, float> categoryMult;
    signed char priority;
public:
    BGSSoundCategorySnapshot() : priority(50) { formType = 152; }
    virtual ~BGSSoundCategorySnapshot();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1402da510
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::Create();
}   // namespace f4m_1402da510

// @f4 0x1402da590
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402da5a0 {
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
}   // namespace f4m_1402da5a0

// @f4 0x1402da620
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:301
namespace f4m_1402da630 {
struct ListNode
{
    void* key;
    uint64_t unk08;
    ListNode* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t bucketCount;
    uint64_t unk08;
    ListNode* sentinel;
};

// Looks up a key in the bucket chain, stopping at the end sentinel.
ListNode* BSTScatterTableKernel_GetAt(HashTable* self, ListNode* buckets, uint32_t hash, void** keyPtr)
{
    ListNode* found = 0;
    if (buckets)
    {
        uint32_t index = (self->bucketCount - 1) & hash;
        ListNode* node = &buckets[index];
        if (node)
        {
            if (node->next != found)
            {
                void* key = *keyPtr;
                do
                {
                    if (node->key == key)
                    {
                        found = node;
                        break;
                    }
                    node = node->next;
                } while (node != found && node != self->sentinel);
            }
        }
    }
    return found;
}
}   // namespace f4m_1402da630

// @f4 0x1402da680
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1133
namespace f4m_1402da690 {
struct BGSSoundCategory;

struct ScatterEntry1402da690 {
    BGSSoundCategory* key;
    float value;
    uint32_t pad0C;
    ScatterEntry1402da690* next;
};

struct ScatterTable1402da690 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t pad08;
    uint32_t pad0C;
    ScatterEntry1402da690* sentinel;
    uint64_t pad18;
    ScatterEntry1402da690* entries;

    bool GetAtImpl(BGSSoundCategory* const& aKey, float& aValue) const;
};

extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1402da690
bool ScatterTable1402da690::GetAtImpl(BGSSoundCategory* const& aKey, float& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, (uint64_t)aKey, 0);

    ScatterEntry1402da690* result = 0;
    if (entries) {
        ScatterEntry1402da690* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_1402da690

// @f4 0x1402da720
// ConcreteFormFactory<BGSSoundCategorySnapshot,152>::GetFormID   tesform.h:219
namespace f4m_1402da730 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundCategorySnapshot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundCategorySnapshotFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x98);
}
}   // namespace f4m_1402da730

// @f4 0x1402da730
// ConcreteFormFactory<BGSSoundCategorySnapshot,152>::GetFormName   tesform.h:215
namespace f4m_1402da740 {
void* ConcreteFormFactory_GetFormName(void** block)
{
    return block[1];
}
}   // namespace f4m_1402da740

// @f4 0x1402da740
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:236
namespace f4m_1402da750 {
// BSTScatterTableEntry<BGSSoundCategory*, float>: one slot of the hash table.
struct BGSSoundCategoryFloatEntry {
    void* key;
    float value;
    BGSSoundCategoryFloatEntry* next;
};

// BSTScatterTableKernel for keys BGSSoundCategory* and values float: the counts of a hash table.
struct BGSSoundCategoryFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSSoundCategoryFloatEntry* BSTScatterTableKernel_GetNewEntry(BGSSoundCategoryFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSSoundCategoryFloatEntry* BGSSoundCategoryFloatEntryKernel::BSTScatterTableKernel_GetNewEntry(BGSSoundCategoryFloatEntry* entries)
{
    BGSSoundCategoryFloatEntry* entry = nullptr;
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
}   // namespace f4m_1402da750

// @f4 0x1402da7a0
// ConcreteObjectFormFactory<BGSSoundCategorySnapshot,152,121,8>::GetObjectCategory   tesform.h:235
namespace f4m_1402da7b0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundCategorySnapshot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundCategorySnapshotFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1402da7b0

// @f4 0x1402da7b0
// ConcreteObjectFormFactory<BGSSoundCategorySnapshot,152,121,8>::GetObjectName   tesform.h:233
namespace f4m_1402da7c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402da7c0

// @f4 0x1402da7c0
// ConcreteObjectFormFactory<BGSSoundCategorySnapshot,152,121,8>::GetObjectType   tesform.h:234
namespace f4m_1402da7d0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSSoundCategorySnapshot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSSoundCategorySnapshotFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x79);
}
}   // namespace f4m_1402da7d0

// @f4 0x1402da7d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:171
namespace f4m_1402da7e0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1402da7e0

// @f4 0x1402da7f0
// BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>::Hash   bstscattertable.h:1634
namespace f4m_1402da800 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1402da800

// @f4 0x1402da880
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:148
namespace f4m_1402da890 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402da890

// @f4 0x1402da890
// BGSSoundCategorySnapshot::CategoryMapTESFileHelper::QCategoryAsForm   bgssoundcategorysnapshot.h:88
namespace f4m_1402da8a0 {
// Reads the 32-bit value the argument points to.
int BGSSoundCategorySnapshot_CategoryMapTESFileHelper_QCategoryAsForm(int* value) {
    return *value;
}
}   // namespace f4m_1402da8a0

// @f4 0x1402da8a0
// BSTScatterTableDefaultKVStorage<BGSSoundCategory *,float>::QKey   bstscattertable.h:1615
namespace f4m_1402da8b0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_1402da8b0

// @f4 0x1402da8b0
// BSTScatterTableEntry<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1402da8c0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1402da8c0

// @f4 0x1402da8c0
// BSTHashMapBase<BSTHashMapTraits<BGSSoundCategory *,float,BSTDefaultScatterTable<BGSSoundCategory *,float> > >::QSize   bsthashmap.h:309
namespace f4m_1402da8d0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1402da8d0

// @f4 0x1402da8d0
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1243
namespace f4m_1402da8e0 {
struct Unk1402da8e0 {
    int unk00;
    int unk04;
    int unk08;
};

int BSTScatterTableBase_QSizeImpl(Unk1402da8e0* self) {
    return self->unk04 - self->unk08;
}
}   // namespace f4m_1402da8e0

// @f4 0x1402da8e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:163
namespace f4m_1402da8f0 {
// src: reasoned name

extern unsigned char DAT_1436e0f78[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e0f78;
}
}   // namespace f4m_1402da8f0

// @f4 0x1402da8f0
// BSTScatterTableDefaultKVStorage<BGSSoundCategory *,float>::QValue   bstscattertable.h:1616
namespace f4m_1402da900 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402da900

// @f4 0x1402da900
// BSTScatterTableEntry<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402da910 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402da910

// @f4 0x1402da910
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402da920 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402da920
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402daa60
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:370
namespace f4m_1402daa70 {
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
}   // namespace f4m_1402daa70

// @f4 0x1402dabb0
// BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSoundCategory *>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1077
namespace f4m_1402dabc0 {
struct HashMap_1402dabc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402dabc0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402dabc0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1402dabc0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402dabc0

// @f4 0x1429c0d20
// `anonymous namespace'::`dynamic initializer for 'sSoundCategorySnapshotFactory''   bgssoundcategorysnapshot.cpp:22
namespace f4m_1429c0d30 {
extern void* sSoundCategorySnapshotFactory_f;
extern void* DAT_142c6d988[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sSoundCategorySnapshotFactory();
int atexit_f(void (*apFunc)());

void init_sSoundCategorySnapshotFactory()
{
	IFormFactory_RegisterFormFactory(0x98, &sSoundCategorySnapshotFactory_f);
	sSoundCategorySnapshotFactory_f = DAT_142c6d988;
	atexit_f(destroy_sSoundCategorySnapshotFactory);
}
}   // namespace f4m_1429c0d30
