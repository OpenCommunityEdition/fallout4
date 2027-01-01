#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include <new>
#include <stddef.h>
#include <intrin.h>

// @f4 0x1401596d0
// TESFullName::InitializeDataComponent   tesfullname.cpp:42
namespace f4m_1401596e0 {
struct StringEntry;

struct FixedString {
    StringEntry* entry;
};

struct TaggedEntry {
    const void* dispatch;
    FixedString tag;
    void TESFullName_InitializeDataComponent();
};

extern FixedString DAT_1458d0690;
extern uint32_t DAT_1458d0698;
extern __declspec(thread) int32_t etMemContextS;

extern void BGSLocalizedString_ctor(FixedString* string, const char* text);
extern void BSFixedStringCS_op_assign(FixedString* destination, const FixedString* source);
extern void QEmptyString_2_destroy_empty();
extern int atexit_f(void (*cleanup)());

struct AllocationContext {
    int32_t previous;

    void Enter(int32_t next) {
        previous = etMemContextS;
        etMemContextS = next;
    }

    void Leave() { etMemContextS = previous; }
};

void TaggedEntry::TESFullName_InitializeDataComponent() {
    AllocationContext context;
    context.Enter(0x62);
    const uint32_t flags = DAT_1458d0698;
    if (!(static_cast<uint8_t>(flags) & 1)) {
        DAT_1458d0698 = flags | 1;
        BGSLocalizedString_ctor(&DAT_1458d0690, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedStringCS_op_assign(&tag, &DAT_1458d0690);
    context.Leave();
}
}   // namespace f4m_1401596e0

// @f4 0x140159760
// TESFullName::ClearDataComponent   tesfullname.cpp:49
namespace f4m_140159770 {
// Does nothing (an empty override or callback).
void TESFullName_ClearDataComponent()
{
}
}   // namespace f4m_140159770

// @f4 0x140159770
// TESFullName::CopyComponent   tesfullname.cpp:131
namespace f4m_140159780 {
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

struct FixedString
{
    const char* text;
};

class TESFullName : public BaseFormComponent
{
public:
    FixedString name;

    void TESFullName_CopyComponent(BaseFormComponent* source);
};

extern __declspec(thread) int32_t etMemContextS;
void BSFixedStringCS_op_assign(FixedString* destination, const FixedString* source);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void TESFullName::TESFullName_CopyComponent(BaseFormComponent* source)
{
    AllocationContextScope context;
    context.Enter(0x62);
    TESFullName* fullName = dynamic_cast<TESFullName*>(source);
    if (fullName)
    {
        BSFixedStringCS_op_assign(&name, &fullName->name);
    }
    context.Leave();
}
}   // namespace f4m_140159780

// @f4 0x140159800
// TESFullName::CompareComponent   tesfullname.cpp:144
namespace f4m_140159810 {
// addr: 0x140159810
// src: RTTI (TESFullName : BaseFormComponent)

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t DAT_1436cdee8[];
extern uint8_t DAT_1436ce220[];

struct BGSLocalizedString_140159810
{
    bool BGSLocalizedString_GetEquals(const char* text) const;

    const char* data;
};

struct TESFullName_140159810
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName() const;

    BGSLocalizedString_140159810 fullName;
};

bool TESFullName_CompareComponent(TESFullName_140159810* self, void* other)
{
    bool different = true;
    if (TESFullName_140159810* otherName =
            (TESFullName_140159810*)__RTDynamicCast(other, 0, DAT_1436cdee8, DAT_1436ce220, 0))
    {
        different = !self->fullName.BGSLocalizedString_GetEquals(otherName->GetFullName());
    }
    return different;
}
}   // namespace f4m_140159810

// @f4 0x140159860
// TESFullName::LoadFullNameChunk   tesfullname.cpp:105
namespace f4m_140159870 {
// Stand-in for the owner: only the field at offset 8 is handed on.
struct RecordOwner
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

int32_t TESFile_GetTESChunk(void* arg);
void BGSLocalizedString_LoadChunk(void* field, void* arg);

// Accepts the argument when it is tagged 'FULL' and the owner exists.
void TESFullName_LoadFullNameChunk(RecordOwner* owner, void* arg)
{
    if (arg == 0)
        return;
    if (owner != 0 && TESFile_GetTESChunk(arg) == 0x4C4C5546)
        BGSLocalizedString_LoadChunk(&owner->unk08, arg);
}
}   // namespace f4m_140159870

// @f4 0x1401598b0
// TESFullName::GetFullNameLength   tesfullname.cpp:55
namespace f4m_1401598c0 {
namespace detail {
// The engine's interned string.  src: RTTI / symbol map
template <class CharT, bool CaseSensitive>
class BSFixedString {
public:
    const CharT* data;
};
}  // namespace detail

typedef detail::BSFixedString<char, true> BSFixedStringCS;

uint32_t GetLocalizedFullNameLength(const BSFixedStringCS& name);
void BGSLocalizedString_ctor_2(BSFixedStringCS* name);
void BSFixedStringCS_op_assign(BSFixedStringCS* name, const BSFixedStringCS* other);
void BSFixedStringCS_dtor(BSFixedStringCS* name);
void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);

class TESFullName {
public:
    virtual ~TESFullName();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4();
    virtual void Function5();
    virtual void Function6();
    virtual uint32_t GetFullNameLength();
};

// One entry of the form-to-name scatter table.
struct FormNameEntry {
    TESForm* key;
    BSFixedStringCS value;
    FormNameEntry* next;
};

// A scatter table from forms to names.  src: modding community (BSTScatterTable)
struct FormNameTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FormNameEntry* sentinel;
    uint64_t allocatorUnk20;
    FormNameEntry* entries;
};

// A position in the table: the entry and the end of the entries.
struct FormNameIterator {
    FormNameIterator(FormNameEntry* entry, FormNameEntry* last) : entry(entry), last(last) {}
    bool operator!=(const FormNameIterator& other) const { return entry != other.entry; }

    FormNameEntry* entry;
    FormNameEntry* last;
};

inline FormNameIterator FormNameEnd(FormNameTable& table) {
    return FormNameIterator(nullptr, table.entries + table.capacity);
}

inline FormNameIterator FormNameFind(FormNameTable& table, TESForm* const& key) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    FormNameEntry* found = nullptr;
    FormNameEntry* entry = table.entries ? &table.entries[hash & (table.capacity - 1)] : nullptr;
    if (entry && entry->next) {
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != table.sentinel);
    }
    return FormNameIterator(found, table.entries + table.capacity);
}

extern FormNameTable DAT_1436d7888;

// Copies the name set for form into name; returns whether there is one.
inline bool GetFormName(TESForm* form, BSFixedStringCS& name) {
    FormNameIterator it = FormNameFind(DAT_1436d7888, form);
    bool found = it != FormNameEnd(DAT_1436d7888);
    if (found) {
        BSFixedStringCS_op_assign(&name, &it.entry->value);
    }
    return found;
}

// The length of a form's display name: from its full-name component, or from the table of names set at run time.
uint32_t TESFullName_GetFullNameLength(TESForm* form) {
    TESFullName* fullName = dynamic_cast<TESFullName*>(form);
    if (fullName) {
        return fullName->GetFullNameLength();
    } else {
        uint32_t length = 0;
        BSFixedStringCS name;
        BGSLocalizedString_ctor_2(&name);
        if (GetFormName(form, name)) {
            length = GetLocalizedFullNameLength(name);
        }
        BSFixedStringCS_dtor(&name);
        return length;
    }
}
}   // namespace f4m_1401598c0

// @f4 0x140159ab0
// TESFullName::ClearSparseFullNames   tesfullname.cpp:562
namespace f4m_140159ac0 {
struct Item {
    uint64_t a;
    uint64_t b;
    void* c;
};

extern Item* DAT_1436d78b0;
extern uint64_t DAT_1436d7894;
extern uint32_t DAT_1436d789c;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void BSFixedStringCS_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);

static inline void FreeMemory(void* ptr)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(ptr, false);
}

void TESFullName_ClearSparseFullNames()
{
    Item* arr = DAT_1436d78b0;
    if (arr) {
        uint32_t count = (uint32_t)DAT_1436d7894;
        if (count) {
            do {
                --count;
                if (arr->c) {
                    BSTScatterTableKernel_NoOpFunctor(arr, &arr->b);
                    arr->c = nullptr;
                    BSFixedStringCS_dtor(&arr->b);
                }
                ++arr;
            } while (count);
        }
        FreeMemory(DAT_1436d78b0);
        DAT_1436d78b0 = nullptr;
    }
    DAT_1436d7894 = 0;
    DAT_1436d789c = 0;
}
}   // namespace f4m_140159ac0

// @f4 0x140159b80
// TESFullName::SetSparseFullName   tesfullname.cpp:570
namespace f4m_140159b90 {
// The request slot handed to the helpers; the owner is its first word.
// src: reasoned name
struct RequestSlot {
    void* m_pOwner;             // 0x00
};

// The result slot the helpers fill in.  src: reasoned name
struct ResultSlot {
    int32_t m_iValue;           // 0x00
};

// The queue the helpers operate on.  src: reasoned name
extern "C" char DAT_1436d7890[];

// The queue's data pointer.  src: reasoned name
extern "C" char* DAT_1436d78b0;

// Tests the argument against the owner.  src: traced callee
extern "C" bool BGSLocalizedString_QEmpty(void* argument);

// Reads the current value of the owner.  src: traced callee
extern "C" void BSCRC32_GenerateCRC(void* value, void* owner, uint32_t unused);

// Stores the request in the queue.  src: traced callee
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt(void* queue, char* data, int32_t value,
                              RequestSlot* request, ResultSlot* result);

// Tries to find the argument in the queue.  src: traced callee
extern "C" bool BSTScatterTableKernel_SetAt(void* queue, char* data, int32_t value,
                              RequestSlot* request, void* argument, ResultSlot* result);

// Advances the queue to its next entry.  src: traced callee
extern "C" void BSTScatterTableBase_Rehash(void* queue);

// Stores the request, or retries until the queue accepts the argument.
// src: reasoned name
void TESFullName_SetSparseFullName(RequestSlot request, void* argument)
{
    void* owner = request.m_pOwner;
    ResultSlot result;

    if (BGSLocalizedString_QEmpty(argument))
    {
        int32_t value;
        BSCRC32_GenerateCRC(&value, owner, 0);
        BSTScatterTableKernel_ConditionalRemoveAt(DAT_1436d7890, DAT_1436d78b0, value, &request, &result);
    }
    else
    {
        int32_t value;
        BSCRC32_GenerateCRC(&value, owner, 0);
        int32_t current = value;
        while (!BSTScatterTableKernel_SetAt(DAT_1436d7890, DAT_1436d78b0, current,
                              &request, argument, &result))
        {
            BSTScatterTableBase_Rehash(DAT_1436d7890);
        }
    }
}
}   // namespace f4m_140159b90

// @f4 0x140159c70
// BSCRC32::CRC<TESForm const *>   bscrc32.h:107
namespace f4m_140159c80 {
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
}   // namespace f4m_140159c80

// @f4 0x140159c90
// BSCRC32::CRC<TESForm const *>   bscrc32.h:96
namespace f4m_140159ca0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140159ca0

// @f4 0x140159cb0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:606
namespace f4m_140159cc0 {
// Entry value with an out-of-line destructor.  src: reasoned (layout from use)
struct ScatterTableValue140159cc0 { void* data; };
extern void BSFixedStringCS_dtor(ScatterTableValue140159cc0* value);

struct ScatterTableEntry140159cc0
{
    uint64_t key;
    ScatterTableValue140159cc0 value;
    ScatterTableEntry140159cc0* next;
};

struct ScatterTable140159cc0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140159cc0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_140159cc0(ScatterTable140159cc0* table, ScatterTableEntry140159cc0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140159cc0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140159cc0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140159cc0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSFixedStringCS_dtor(&entry->value);
                    } else {
                        entry->next = 0;
                        BSFixedStringCS_dtor(&entry->value);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140159cc0

// @f4 0x140159db0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:342
namespace f4m_140159dc0 {
struct HashNode {
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable {
    uint8_t header[4];
    uint32_t bucketCount;
    uint8_t reserved[8];
    HashNode* sentinel;
};

void BSFixedStringCS_op_assign(void* context, uint64_t* value);

bool BSTScatterTableKernel_GetAt(HashTable* table, HashNode* buckets, uint32_t hash, const uint64_t* key, void* context)
{
    HashNode* found = nullptr;
    if (buckets != nullptr) {
        HashNode* node = &buckets[hash & (table->bucketCount - 1)];
        if (node != nullptr && node->next != nullptr) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != nullptr && node != table->sentinel);
        }
    }
    bool hit = found != nullptr;
    if (hit) {
        BSFixedStringCS_op_assign(context, &found->value);
    }
    return hit;
}
}   // namespace f4m_140159dc0

// @f4 0x140159e20
// BSTScatterTableBase<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:962
namespace f4m_140159e30 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct HashMapValue {
    uint64_t data;
};

void BSFixedStringCS_dtor(HashMapValue* value);

struct HashMapEntry {
    uint64_t key;
    HashMapValue value;
    HashMapEntry* next;
};

struct HashMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    HashMapEntry* sentinel;
    HashMapEntry* entries;
};

typedef void (*HashMapEntryVisitor)(HashMapEntry* entry, HashMapValue* value);

void BSTScatterTableBase_KillTable(HashMap* map, HashMapEntryVisitor visitor, bool freeEntries)
{
    HashMapEntry* entries = map->entries;
    if (entries) {
        uint32_t count = map->capacity;
        while (count != 0) {
            --count;
            if (entries->next) {
                visitor(entries, &entries->value);
                entries->next = 0;
                BSFixedStringCS_dtor(&entries->value);
            }
            ++entries;
        }
        if (freeEntries) {
            HashMapEntry* block = map->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(block, false);
            map->capacity = 0;
            map->entries = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
}
}   // namespace f4m_140159e30

// @f4 0x140159f00
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:438
namespace f4m_140159f10 {
struct ValObj_140159f10 {
    uint64_t data;
};

extern "C" {
void BSFixedStringCS_ctor(ValObj_140159f10* dst, const ValObj_140159f10* src);
void BSFixedStringCS_op_assign(ValObj_140159f10* dst, const ValObj_140159f10* src);
}

struct ScatterEntry_140159f10;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_140159f10* dst, ScatterEntry_140159f10* next, const uint64_t* key, const ValObj_140159f10* value);

struct ScatterEntry_140159f10 {
    uint64_t key;
    ValObj_140159f10 value;
    ScatterEntry_140159f10* next;

    ScatterEntry_140159f10(ScatterEntry_140159f10* nextEntry, const uint64_t& newKey, const ValObj_140159f10& newValue) {
        key = newKey;
        BSFixedStringCS_ctor(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_140159f10;
extern ScatterEntry_140159f10* BSTScatterTableKernel_GetNewEntry(ScatterTable_140159f10* table, ScatterEntry_140159f10* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140159f10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140159f10* sentinel;
    bool SetAt(ScatterEntry_140159f10* entries, uint32_t hash, const uint64_t* key, const ValObj_140159f10* value);
};

// src: PC_PDB_2019 0x140159f10
bool ScatterTable_140159f10::SetAt(ScatterEntry_140159f10* entries, uint32_t hash, const uint64_t* key, const ValObj_140159f10* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140159f10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140159f10(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140159f10* cur = entry;
            do {
                if (cur->key == *key) {
                    BSFixedStringCS_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140159f10* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140159f10* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140159f10), entry, sizeof(ScatterEntry_140159f10));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140159f10

// @f4 0x14015a070
// BSTScatterTableBase<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1058
namespace f4m_14015a080 {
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
}   // namespace f4m_14015a080

// @f4 0x14015a1b0
// BSTScatterTableDefaultKVStorage<TESForm const *,BGSLocalizedString>::BSTScatterTableDefaultKVStorage<TESForm const *,BGSLocalizedString>   bstscattertable.h:1611
namespace f4m_14015a1c0 {
struct RefPtr_14015a1c0 {
    void* pointee;
};

void BSFixedStringCS_ctor(RefPtr_14015a1c0* self, const RefPtr_14015a1c0* rhs);

struct RefCountedHolder_14015a1c0 {
    int64_t unk00;
    RefPtr_14015a1c0 unk08;
};

RefCountedHolder_14015a1c0* BSTScatterTableDefaultKVStorage_ctor(RefCountedHolder_14015a1c0* self, const RefCountedHolder_14015a1c0* rhs, const RefPtr_14015a1c0* extra)
{
    self->unk00 = rhs->unk00;
    BSFixedStringCS_ctor(&self->unk08, extra);
    return self;
}
}   // namespace f4m_14015a1c0

// @f4 0x14015a1e0
// BSTScatterTableEntry<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_14015a1f0 {
extern "C" void BSFixedStringCS_ctor(void* self, void* src);

struct Result_14015a1f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Result_14015a1f0* BSTScatterTableEntry_ctor(Result_14015a1f0* self, uint64_t value, uint64_t* src, void* arg)
{
    self->unk00 = *src;
    BSFixedStringCS_ctor(reinterpret_cast<uint8_t*>(self) + 8, arg);
    self->unk10 = value;
    return self;
}
}   // namespace f4m_14015a1f0

// @f4 0x14015a250
// BGSLocalizedString::BGSLocalizedString
namespace f4m_14015a260 {
void BSFixedStringCS_ctor(void* apThis);

void* BGSLocalizedString_ctor_3(void* apThis)
{
	BSFixedStringCS_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14015a260

// @f4 0x14015a2b0
// BSTScatterTableBase<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1024
namespace f4m_14015a2c0 {
struct MemoryManager;
struct StringEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

inline void ReleaseStorage(void* storage)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
}

struct WideFixedString
{
    StringEntry* entry;
};

struct Bucket
{
    uint64_t key;
    WideFixedString value;
    Bucket* next;
};

void BSTScatterTableKernel_NoOpFunctor(Bucket* bucket, WideFixedString* value);
void BSFixedStringCS_dtor(WideFixedString* value);

struct WideStringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Bucket* endOfChain;
    void* allocator;
    Bucket* buckets;

    void BSTScatterTableBase_dtor();
};

void WideStringTable::BSTScatterTableBase_dtor()
{
    Bucket* bucket = buckets;
    if (bucket)
    {
        for (uint32_t remaining = capacity; remaining; )
        {
            --remaining;
            if (bucket->next)
            {
                BSTScatterTableKernel_NoOpFunctor(bucket, &bucket->value);
                bucket->next = 0;
                BSFixedStringCS_dtor(&bucket->value);
            }
            ++bucket;
        }
        ReleaseStorage(buckets);
        capacity = 0;
        freeCount = 0;
        buckets = 0;
        nextFree = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        nextFree = 0;
    }
}
}   // namespace f4m_14015a2c0

// @f4 0x14015a410
// BSTScatterTableEntry<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14015a420 {
struct MemoryManager;
struct FixedString
{
    const char* text;
};

struct NamedBinding
{
    void* dispatch;
    FixedString name;
    void* target;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void BSFixedStringCS_dtor(FixedString* name);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

NamedBinding* BSTScatterTableEntry_scalar_deleting_destructor(NamedBinding* binding, uint32_t flags)
{
    binding->target = 0;
    BSFixedStringCS_dtor(&binding->name);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, binding, false);
    }
    return binding;
}
}   // namespace f4m_14015a420

// @f4 0x14015a480
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14015a490 {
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

// BSTScatterTableEntry<TESForm*, BGSLocalizedString>: one slot of the hash table.
struct TESFormBGSLocalizedStringEntry {
    void* key;
    void* value;
    TESFormBGSLocalizedStringEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm*, BGSLocalizedString>>
struct TESFormBGSLocalizedStringEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFormBGSLocalizedStringEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESFormBGSLocalizedStringEntry), 0, false);
}
}   // namespace f4m_14015a490

// @f4 0x14015a500
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:209
namespace f4m_14015a510 {
extern "C" void BSFixedStringCS_ctor(void* self, void* src);

extern "C" void BSTScatterTableKernel_ConstructEntry(void* self, void* a2, void** a3, void* a4)
{
    if (self == nullptr)
        return;
    uint64_t* p = reinterpret_cast<uint64_t*>(self);
    p[0] = *reinterpret_cast<uint64_t*>(a3);
    BSFixedStringCS_ctor(reinterpret_cast<uint8_t*>(self) + 8, a4);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = a2;
}
}   // namespace f4m_14015a510

// @f4 0x14015a540
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14015a550 {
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
}   // namespace f4m_14015a550

// @f4 0x14015a5b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:301
namespace f4m_14015a5c0 {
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
}   // namespace f4m_14015a5c0

// @f4 0x14015a610
// BSTScatterTableBase<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_14015a620 {
// Looks a 64-bit key up in a scatter table; when it is there, assigns its value to the given one. Returns whether
// it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// A value assigned through a call (a string-like handle); a private stand-in.
class TableValue
{
public:
    void BSFixedStringCS_op_assign(const TableValue& other);  // assigns another value

    void* handle;
};

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        TableValue value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, TableValue& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl(const uint64_t& key, TableValue& value) const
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
        value.BSFixedStringCS_op_assign(result->value);
    return found;
}
}   // namespace f4m_14015a620

// @f4 0x14015a6b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:236
namespace f4m_14015a6c0 {
// BSTScatterTableEntry<TESForm*, BGSLocalizedString>: one slot of the hash table.
struct TESFormBGSLocalizedStringEntry {
    void* key;
    void* value;
    TESFormBGSLocalizedStringEntry* next;
};

// BSTScatterTableKernel for keys TESForm* and values BGSLocalizedString: the counts of a hash table.
struct TESFormBGSLocalizedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFormBGSLocalizedStringEntry* BSTScatterTableKernel_GetNewEntry(TESFormBGSLocalizedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFormBGSLocalizedStringEntry* TESFormBGSLocalizedStringEntryKernel::BSTScatterTableKernel_GetNewEntry(TESFormBGSLocalizedStringEntry* entries)
{
    TESFormBGSLocalizedStringEntry* entry = nullptr;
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
}   // namespace f4m_14015a6c0

// @f4 0x14015a710
// BSTScatterTableDefaultHashPolicy<TESForm const *>::Hash   bstscattertable.h:1634
namespace f4m_14015a720 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14015a720

// @f4 0x14015a7a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:148
namespace f4m_14015a7b0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14015a7b0

// @f4 0x14015a7b0
// BSTScatterTableDefaultKVStorage<TESForm const *,BGSLocalizedString>::QKey   bstscattertable.h:1615
namespace f4m_14015a7c0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_14015a7c0

// @f4 0x14015a7c0
// BSTScatterTableEntry<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14015a7d0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14015a7d0

// @f4 0x14015a7d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:163
namespace f4m_14015a7e0 {
extern uint32_t DAT_1436d78b8;

// Returns the address of a static data block (first word 0xDEADBEEF).
uint32_t* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_1436d78b8;
}
}   // namespace f4m_14015a7e0

// @f4 0x14015a7e0
// BSTScatterTableDefaultKVStorage<TESForm const *,BGSLocalizedString>::QValue   bstscattertable.h:1616
namespace f4m_14015a7f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14015a7f0

// @f4 0x14015a7f0
// BSTScatterTableEntry<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14015a800 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14015a800

// @f4 0x14015a800
// BSTScatterTableBase<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14015a810 {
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
}   // namespace f4m_14015a810
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14015a910
// BSTHashMapBase<BSTHashMapTraits<TESForm const *,BGSLocalizedString,BSTDefaultScatterTable<TESForm const *,BGSLocalizedString> > >::Remove   bsthashmap.h:238
namespace f4m_14015a920 {
struct UnkTable_14015a920
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14015a920
{
    uint64_t unk00;
    UnkTable_14015a920 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_14015a920* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14015a920* owner, uint64_t* key)
{
    UnkTable_14015a920* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14015a920

// @f4 0x14015a960
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:691
namespace f4m_14015a970 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_14015a970

// @f4 0x14015a980
// BSTScatterTableBase<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1159
namespace f4m_14015a990 {
struct StringEntry;
struct InternedString;
struct StringErasePolicy {};

struct StringTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    StringEntry* chainEnd;
    void* allocator;
    StringEntry* entries;

    bool BSTScatterTableBase_RemoveImpl(InternedString* const& key);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uintptr_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(StringTable* table, StringEntry* entries, uint32_t hash,
                   InternedString* const& key, StringErasePolicy* policy);

bool StringTable::BSTScatterTableBase_RemoveImpl(InternedString* const& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, reinterpret_cast<uintptr_t>(key), 0);
    StringErasePolicy policy;
    return BSTScatterTableKernel_ConditionalRemoveAt(this, entries, hash, key, &policy);
}
}   // namespace f4m_14015a990

// @f4 0x14015a9e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:370
namespace f4m_14015a9f0 {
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
}   // namespace f4m_14015a9f0

// @f4 0x14015ab30
// BSTScatterTableBase<BSTScatterTableTraits<TESForm const *,BGSLocalizedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm const *>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1077
namespace f4m_14015ab40 {
struct HashMap_14015ab40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14015ab40* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14015ab40* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14015ab40* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14015ab40

// @f4 0x1429ac140
// `anonymous namespace'::`dynamic initializer for 'SparseFullNameMap''   tesfullname.cpp:36
namespace f4m_1429ac150 {
extern uint8_t destroy_SparseFullNameMap;
void* atexit_f(void*);

void* init_SparseFullNameMap(void) {
    return atexit_f(&destroy_SparseFullNameMap);
}
}   // namespace f4m_1429ac150

// @f4 0x142b57d60
// `anonymous namespace'::`dynamic atexit destructor for 'SparseFullNameMap''
namespace f4m_142b57d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d7890;
void BSTScatterTableBase_dtor(void *object);

void destroy_SparseFullNameMap_2() { BSTScatterTableBase_dtor(&DAT_1436d7890); }
}   // namespace f4m_142b57d70
