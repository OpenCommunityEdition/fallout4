#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140568730
// BGSKeyword::BGSKeyword   bgskeyword.cpp:33
namespace f4m_140568740 {
uint64_t TESForm_ctor();
uint64_t BSFixedString_ctor(uint64_t);
uint64_t TESForm_InitializeData(uint64_t);
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);

extern unsigned char DAT_142cb5188[];

uint64_t BGSKeyword_ctor(uint64_t arg1)
{
    TESForm_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb5188);
    BSFixedString_ctor(arg1 + 0x20);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 4;
    TESForm_InitializeData(arg1);
    TESForm_SetInitialized(arg1, 1);
    return arg1;
}
}   // namespace f4m_140568740

// @f4 0x140568780
// BGSKeyword::~BGSKeyword   bgskeyword.cpp:41
namespace f4m_140568790 {
uint64_t BGSKeyword_ClearData();
uint64_t BSFixedString_dtor(uint64_t);
uint64_t TESForm_dtor(uint64_t);

extern unsigned char DAT_142cb5188[];

uint64_t BGSKeyword_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb5188);
    BGSKeyword_ClearData();
    BSFixedString_dtor(arg1 + 0x20);
    return TESForm_dtor(arg1);
}
}   // namespace f4m_140568790

// @f4 0x1405687c0
// BGSKeyword::KillSDM   bgskeyword.cpp:48
namespace f4m_1405687d0 {
// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // Frees the block and empties the array.
    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

extern HeapArray BGSKeyword_pTypedKeywordsA[19];

// Empties all nineteen global lists.
void BGSKeyword_KillSDM()
{
    HeapArray* list = BGSKeyword_pTypedKeywordsA;
    for (size_t i = 19; i != 0; --i)
    {
        list->Clear();
        ++list;
    }
}
}   // namespace f4m_1405687d0

// @f4 0x140568810
// BGSKeyword::InitializeData   bgskeyword.cpp:57
namespace f4m_140568820 {
void TESForm_InitializeData();

void BGSKeyword_InitializeData(void)
{
    TESForm_InitializeData();
    return;
}
}   // namespace f4m_140568820

// @f4 0x140568820
// BGSKeyword::ClearData   bgskeyword.cpp:70
namespace f4m_140568830 {
// src: PC_PDB_2019 0x140568830
namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

class BGSAttractionRule;

class BGSKeyword : public TESForm {
public:
    virtual void ClearData();

    BSFixedString cFormEditorID; // 0x20
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class StoragePolicy>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* pAllocator;
    Entry* pEntries;
};

template <class Key, class Value, class StoragePolicy, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {};

template <class Traits>
struct BSTScatterTableKernel;

template <class Key, class Value, class StoragePolicy, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, StoragePolicy, HashPolicy, Allocator, MinSize> > {
    typedef BSTScatterTableEntry<Key, Value, StoragePolicy> Entry;

    __forceinline bool RemoveAt(Entry* apEntries, unsigned int auiHash, const Key& arKey)
    {
        if (apEntries) {
            Entry* pEntry = apEntries + ((uiSize - 1) & auiHash);
            if (pEntry->pNext) {
                Entry* pPrev = 0;
                do {
                    if (pEntry->key == arKey) {
                        Entry* pNext = pEntry->pNext;
                        if (pNext == pSentinel) {
                            if (pPrev)
                                pPrev->pNext = pSentinel;
                            pEntry->pNext = 0;
                        } else {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                            pNext->pNext = 0;
                        }
                        ++uiFreeCount;
                        return true;
                    }
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);
            }
        }
        return false;
    }

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    Entry* pSentinel;
};

template <class Key, class Value>
struct BSTDefaultScatterTable {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<
        Key,
        Value,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<Entry>,
        8
    > Traits;
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void RemoveAt(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey), 0);
        kKernel.RemoveAt(kAllocator.pEntries, uiHash, arKey);
    }

    Kernel kKernel;
    BSTScatterTableHeapAllocator<Entry> kAllocator;
};

template <class Key, class Value, template<class, class> class Table>
class BSTHashMap : public Table<Key, Value> {
};

extern BSTHashMap<BGSKeyword*, BGSAttractionRule*, BSTDefaultScatterTable> DAT_143713b70;

void BGSKeyword::ClearData()
{
    TESForm::ClearData();
    DAT_143713b70.RemoveAt(this);
}
}   // namespace f4m_140568830

// @f4 0x140568cc0
// BGSKeyword::IsType   bgskeyword.cpp:232
namespace f4m_140568cd0 {
uint16_t BGSKeyword_GetIndexForTypedKeyword();

bool BGSKeyword_IsType()
{
    return BGSKeyword_GetIndexForTypedKeyword() != 0xffff;
}
}   // namespace f4m_140568cd0

// @f4 0x140568ce0
// BGSKeyword::InitItemImpl   bgskeyword.cpp:242
namespace f4m_140568cf0 {
class TESFile;

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: PC_PDB_2019 (layout); virtual functions: modding community
class TESForm
{
public:
    virtual ~TESForm();
    virtual void InitItemImpl();

    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    void* pSourceFiles;         // 08
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t cFormType;          // 1a
};

// src: PC_PDB_2019
class BGSAttractionRule : public TESForm
{
};

class BGSKeyword;

// src: PC_PDB_2019 (BSTScatterTableEntry<const BGSKeyword*, BGSAttractionRule*, BSTScatterTableDefaultKVStorage>)
struct AttractionRuleEntry
{
    const BGSKeyword* key;          // 00
    BGSAttractionRule* value;       // 08
    AttractionRuleEntry* next;      // 10
};

// src: PC_PDB_2019 (BSTScatterTableKernel<...>::NoOpPreviousValueFunctor)
struct NoOpPreviousValueFunctor
{
};

// src: PC_PDB_2019 (BSTHashMap<const BGSKeyword*, BGSAttractionRule*>; layout from the code)
struct AttractionRuleMap
{
    bool BSTScatterTableKernel_SetAt(AttractionRuleEntry* apEntries, uint32_t auiHash, const BGSKeyword* const& arKey,
                       BGSAttractionRule* const& arValue, NoOpPreviousValueFunctor& arFunctor);  // SetAt
    void BSTScatterTableBase_Rehash();                                                                       // Rehash

    static uint32_t CalcHash(const BGSKeyword* apKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)apKey, 0);
        return hash;
    }

    AttractionRuleEntry* Find(const BGSKeyword* apKey) const
    {
        const uint32_t hash = CalcHash(apKey);
        AttractionRuleEntry* result = 0;
        if (m_entries) {
            AttractionRuleEntry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == apKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    bool GetAt(const BGSKeyword* const& arKey, BGSAttractionRule*& arValue) const
    {
        AttractionRuleEntry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    void SetAt(const BGSKeyword* apKey, BGSAttractionRule* const& arValue)
    {
        const uint32_t hash = CalcHash(apKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt(m_entries, hash, apKey, arValue, functor))
            BSTScatterTableBase_Rehash();
    }

    __forceinline void Remove(const BGSKeyword* apKey)
    {
        const uint32_t hash = CalcHash(apKey);
        AttractionRuleEntry* entries = m_entries;
        if (!entries)
            return;
        AttractionRuleEntry* entry = &entries[hash & (m_capacity - 1)];
        if (!entry->next)
            return;
        AttractionRuleEntry* prev = 0;
        do {
            if (entry->key == apKey) {
                AttractionRuleEntry* next = entry->next;
                if (next == m_sentinel) {
                    if (prev)
                        prev->next = m_sentinel;
                    entry->next = 0;
                    ++m_freeCount;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(AttractionRuleEntry), next, sizeof(AttractionRuleEntry));
                    next->next = 0;
                    ++m_freeCount;
                }
                return;
            }
            prev = entry;
            entry = entry->next;
        } while (entry != m_sentinel);
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;                // 04
    uint32_t m_freeCount;               // 08
    uint32_t m_freeIndex;               // 0c
    AttractionRuleEntry* m_sentinel;    // 10
    uint8_t pad18[0x20 - 0x18];
    AttractionRuleEntry* m_entries;     // 20
};

extern AttractionRuleMap DAT_143713b70;     // the attraction rule of each keyword

// src: PC_PDB_2019
class BGSKeyword : public TESForm
{
public:
    virtual void InitItemImpl();

    const char* cFormEditorID;      // 20 (a BSFixedString)
};

// src: PC_PDB_2019 (BGSKeyword::InitItemImpl)
void BGSKeyword::InitItemImpl()
{
    BGSAttractionRule* pattractionRule;
    if (DAT_143713b70.GetAt(this, pattractionRule) && pattractionRule && !IsInitialized()) {
        do {
            uint32_t uitempint = (uint32_t)(uintptr_t)pattractionRule;
            if (uitempint) {
                TESForm::AddCompileIndex(uitempint, GetFile(-1));
                pattractionRule = dynamic_cast<BGSAttractionRule*>(TESForm::GetFormByNumericID(uitempint));
                if (!pattractionRule)
                    break;
            }
            if (pattractionRule->cFormType == 0x97) {
                DAT_143713b70.SetAt(this, pattractionRule);
                return;
            }
        } while (false);
        DAT_143713b70.Remove(this);
    }
}
}   // namespace f4m_140568cf0

// @f4 0x140568f50
// BGSKeyword::GetDisplayName   bgskeyword.cpp:174
namespace f4m_140568f60 {
void TESFullName_GetFullName();

void BGSKeyword_GetDisplayName(void)
{
    TESFullName_GetFullName();
    return;
}
}   // namespace f4m_140568f60

// @f4 0x140568f60
// BGSKeyword::GetAttractionRuleForKeyword   bgskeyword.cpp:277
namespace f4m_140568f70 {
// src: RTTI (class key)
class BGSAttractionRule;

// src: RTTI (class key)
class BGSKeyword;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the keyword to its attraction rule hash table.  src: reasoned (key, value, next: 24 bytes)
struct AttractionRuleEntry {
    const BGSKeyword* key;
    BGSAttractionRule* value;
    AttractionRuleEntry* next;
};

// A hash table from keyword to its attraction rule.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct AttractionRuleMap {
    AttractionRuleEntry* Find(const BGSKeyword* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        AttractionRuleEntry* entry = &entries[hash & (capacity - 1)];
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
    AttractionRuleEntry* sentinel;
    uint64_t pad20;
    AttractionRuleEntry* entries;
};

// The keyword to its attraction rule table.  src: reasoned (read by the getter below)
extern AttractionRuleMap DAT_143713b68;

// src: RTTI
class BGSKeyword {
public:
    static BGSAttractionRule* GetAttractionRuleForKeyword(const BGSKeyword* keyword);
};

// The attraction rule of a keyword, or none.  src: modding community (Buffout 4 PDB)
BGSAttractionRule* BGSKeyword::GetAttractionRuleForKeyword(const BGSKeyword* keyword)
{
    BGSAttractionRule* result = 0;
    AttractionRuleEntry* entry = DAT_143713b68.Find(keyword);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140568f70

// @f4 0x140568fe0
// BGSKeyword::GetIndexForTypedKeyword   bgskeyword.cpp:184
namespace f4m_140568ff0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class K>
    uint32_t GetItemIndex(const K& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < this->size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(this->data)[i] == item) {
                index = i;
            }
        }
        return index;
    }
};

class BGSKeyword
{
public:
    enum KeywordType
    {
        KT_NONE = 0,
        KT_COUNT = 19
    };

    static unsigned short GetIndexForTypedKeyword(const BGSKeyword* keyword, KeywordType type);
};

extern BSTArray<BGSKeyword*> BGSKeyword_pTypedKeywordsA[BGSKeyword::KT_COUNT];

// src: PC_PDB_2019 0x140568ff0
unsigned short BGSKeyword::GetIndexForTypedKeyword(const BGSKeyword* keyword, KeywordType type)
{
    unsigned short index = 0xFFFF;
    if (type > KT_NONE && type < KT_COUNT) {
        uint32_t found = BGSKeyword_pTypedKeywordsA[type].GetItemIndex(keyword);
        if (found != (uint32_t)-1 && found < 0xFFFF) {
            index = (unsigned short)found;
        }
    }
    return index;
}
}   // namespace f4m_140568ff0

// @f4 0x140569060
// BGSKeyword::GetTypedKeywordByIndex   bgskeyword.cpp:206
namespace f4m_140569070 {
struct FormTable {
    void** entries;
    uint32_t reserved0;
    uint32_t reserved1;
    uint32_t capacity;
    uint32_t reserved2;
};

extern FormTable BGSKeyword_pTypedKeywordsA[];

void* BGSKeyword_GetTypedKeywordByIndex(int type, uint16_t index) {
    if (type > 0 && type < 19) {
        if (index < BGSKeyword_pTypedKeywordsA[type].capacity) return BGSKeyword_pTypedKeywordsA[type].entries[index];
    }
    return 0;
}
}   // namespace f4m_140569070

// @f4 0x1405690a0
// BGSKeyword::ClearTypedKeywordArrays   bgskeyword.cpp:220
namespace f4m_1405690b0 {
extern unsigned char BGSKeyword_pTypedKeywordsA[];
extern unsigned char BGSLocAlias_Type[];

void BGSKeyword_ClearTypedKeywordArrays()
{
    uint64_t loopValue1 = reinterpret_cast<uintptr_t>(BGSKeyword_pTypedKeywordsA);
    for (;;) {
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value161 == static_cast<uint64_t>(0))) {
            *reinterpret_cast<uint32_t*>(loopValue1 + 0x10) = 0;
        }
        loopValue1 = (loopValue1 + 0x18);
        if (!(loopValue1 != reinterpret_cast<uintptr_t>(BGSLocAlias_Type))) {
            break;
        }
    }
}
}   // namespace f4m_1405690b0

// @f4 0x1405691c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,BGSAttractionRule *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:606
namespace f4m_1405691d0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1405691d0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405691d0

// @f4 0x1405695e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,BGSAttractionRule *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:438
namespace f4m_1405695f0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405695f0

// @f4 0x140569750
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,BGSAttractionRule *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1058
namespace f4m_140569760 {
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
}   // namespace f4m_140569760

// @f4 0x140569d10
// BGSKeyword::`scalar deleting destructor'
namespace f4m_140569d20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cb5188[];
extern unsigned char DAT_1438cc980[];
void* TESForm_dtor(void*);
void* BGSKeyword_ClearData(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BGSKeyword_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cb5188;
    BGSKeyword_ClearData(apArg1, apArg2);
    BSFixedString_dtor(&apArg1->m20);
    TESForm_dtor(apArg1);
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
}   // namespace f4m_140569d20

// @f4 0x140569ec0
// ConcreteFormFactory<BGSKeyword,4>::Create   tesform.h:210
namespace f4m_140569ed0 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142cb5188[];

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

class BGSKeyword;

void TESForm_ctor(BGSKeyword* form);
void TESForm_InitializeData(BGSKeyword* form);
void TESForm_SetInitialized(BGSKeyword* form, bool set);
void BSFixedString_ctor(void* string);

class BGSKeyword
{
public:
    const void* const* vtable;  // 00
    void* sourceFiles;          // 08
    uint32_t flags;             // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A
    uint8_t unk1B;              // 1B
    uint32_t unk1C;             // 1C
    void* formEditorID;         // 20
};

template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual T* DoCreate();
};

// Allocates a keyword form from the game heap and runs its inline constructor.
template <>
BGSKeyword* ConcreteFormFactory<BGSKeyword, 4>::DoCreate()  // src: RTTI
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    BGSKeyword* keyword = static_cast<BGSKeyword*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(BGSKeyword), 0, false));
    if (keyword)
    {
        TESForm_ctor(keyword);
        keyword->vtable = DAT_142cb5188;
        BSFixedString_ctor(&keyword->formEditorID);
        keyword->formType = 4;
        TESForm_InitializeData(keyword);
        TESForm_SetInitialized(keyword, true);
        return keyword;
    }
    return 0;
}
}   // namespace f4m_140569ed0

// @f4 0x14056a370
// BSTHashMapBase<BSTHashMapTraits<BGSKeyword const *,BGSAttractionRule *,BSTDefaultScatterTable<BGSKeyword const *,BGSAttractionRule *> > >::Remove   bsthashmap.h:238
namespace f4m_14056a380 {
struct UnkTable_14056a380
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14056a380
{
    uint64_t unk00;
    UnkTable_14056a380 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_14056a380* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14056a380* owner, uint64_t* key)
{
    UnkTable_14056a380* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14056a380

// @f4 0x14056a3c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword const *,BGSAttractionRule *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:691
namespace f4m_14056a3d0 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, hash, key, removed);
}
}   // namespace f4m_14056a3d0

// @f4 0x14056a3e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword const *,BGSAttractionRule *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSKeyword const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1159
namespace f4m_14056a3f0 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_14056a3f0(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_14056a3f0

// @f4 0x1429d3c10
// `dynamic initializer for 'BGSKeyword::pTypedKeywordsA''   bgskeyword.cpp:28
namespace f4m_1429d3c20 {
extern unsigned char BGSKeyword_pTypedKeywordsA[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_pTypedKeywordsA();

void init_pTypedKeywordsA()
{
    void* cur = BGSKeyword_pTypedKeywordsA;
    int cur2 = 0x12;
    do
    {
        BSTArrayHeapAllocator_ctor(cur);
        BSTArrayBase_ctor((uint8_t*)cur + 0x10);
        cur = (uint8_t*)cur + 0x18;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    atexit_f(destroy_pTypedKeywordsA);
}
}   // namespace f4m_1429d3c20

// @f4 0x1429d3c60
// `anonymous namespace'::`dynamic initializer for 'KeywordToRuleMap''   bgskeyword.cpp:23
namespace f4m_1429d3c70 {
void destroy_KeywordToRuleMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_KeywordToRuleMap()
{
    atexit_f(destroy_KeywordToRuleMap);
}
}   // namespace f4m_1429d3c70

// @f4 0x1429d3c70
// `anonymous namespace'::`dynamic initializer for 'sKeywordFactory''   bgskeyword.cpp:20
namespace f4m_1429d3c80 {
extern void* sKeywordFactory_f;
extern void* DAT_142cb5438[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sKeywordFactory();
int atexit_f(void (*apFunc)());

void init_sKeywordFactory()
{
	IFormFactory_RegisterFormFactory(4, &sKeywordFactory_f);
	sKeywordFactory_f = DAT_142cb5438;
	atexit_f(destroy_sKeywordFactory);
}
}   // namespace f4m_1429d3c80

// @f4 0x142b6d390
// `dynamic atexit destructor for 'BGSKeyword::pTypedKeywordsA''
namespace f4m_142b6d3a0 {
extern "C" void BSTArray_DestructItems(void* self, uint32_t a, uint32_t b);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" uint8_t BGSLocAlias_Type;

struct Entry_142b6d3a0 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void destroy_pTypedKeywordsA()
{
    Entry_142b6d3a0* entry = reinterpret_cast<Entry_142b6d3a0*>(&BGSLocAlias_Type);
    int32_t count = 0x12;
    do {
        entry = reinterpret_cast<Entry_142b6d3a0*>(reinterpret_cast<uint8_t*>(entry) - 0x18);
        if (entry->data != nullptr) {
            BSTArray_DestructItems(entry, 0, entry->unk10);
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(entry));
            entry->unk10 = 0;
        }
        BSTArrayBase_dtor(&entry->unk10);
        BSTArrayHeapAllocator_dtor(entry);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_142b6d3a0

// @f4 0x142b6d400
// `anonymous namespace'::`dynamic atexit destructor for 'KeywordToRuleMap''
namespace f4m_142b6d410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143713b70;
void BSTScatterTableBase_dtor(void *object);

void destroy_KeywordToRuleMap() { BSTScatterTableBase_dtor(&DAT_143713b70); }
}   // namespace f4m_142b6d410
