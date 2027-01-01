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
