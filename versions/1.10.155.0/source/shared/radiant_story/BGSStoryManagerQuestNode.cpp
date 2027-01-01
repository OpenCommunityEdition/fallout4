#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x1407f4dd0
// BGSStoryManagerQuestNode::AddChild   bgsstorymanagerquestnode.cpp:36
namespace f4m_1407f4de0 {
class Entry;

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Entry** GetData() const { return static_cast<Entry**>(data); }

    uint32_t Find(Entry* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (GetData()[i] == item)
                index = i;
        }
        return index;
    }

    void PushBack(Entry* item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(Entry*));
        if (index != 0xFFFFFFFF)
            new (GetData() + index) Entry*(item);
    }

    void BSTArray_Insert(uint32_t index, Entry* const& item);
};

struct EntryOwner
{
    uint8_t unk00[0x48];
    EntryArray entries;

    void BGSStoryManagerQuestNode_AddChild(Entry* entry, int position);
};

// Adds the entry once: appended when no position is given, otherwise inserted there.
void EntryOwner::BGSStoryManagerQuestNode_AddChild(Entry* entry, int position)
{
    if (entry)
    {
        if (entries.Find(entry) == 0xFFFFFFFF)
        {
            if (position == -1)
                entries.PushBack(entry);
            else
                entries.BSTArray_Insert(position, entry);
        }
    }
}
}   // namespace f4m_1407f4de0

// @f4 0x1407f4eb0
// BGSStoryManagerQuestNode::RemoveChild   bgsstorymanagerquestnode.cpp:51
namespace f4m_1407f4ec0 {
// addr: 0x1407f4ec0
// src: public symbol BGSStoryManagerQuestNode::RemoveChild, PC_PDB_2019 0x1407f4ec0

class TESQuest_1407f4ec0;

// BSTArray<TESQuest*, BSTArrayHeapAllocator>: allocator block, then the base count.
struct QuestChildArray_1407f4ec0
{
    TESQuest_1407f4ec0** data;  // +0x00
    uint32_t capacity;          // +0x08
    uint32_t unk0c;             // +0x0c
    BSTArrayBase base;          // +0x10
};

struct BGSStoryManagerQuestNode_1407f4ec0
{
    uint8_t unk00[0x48];                  // +0x00
    QuestChildArray_1407f4ec0 Children;   // +0x48
};

void BGSStoryManagerQuestNode_RemoveChild(BGSStoryManagerQuestNode_1407f4ec0* self, TESQuest_1407f4ec0* apChild)
{
    int32_t iIndex = -1;
    for (int32_t i = 0; (uint32_t)i < self->Children.base.size && iIndex == -1; ++i)
    {
        if (self->Children.data[i] == apChild)
            iIndex = i;
    }
    uint32_t uiIndex = iIndex;

    if (uiIndex == (uint32_t)-1)
        return;

    if (self->Children.base.size == 1)
    {
        if (self->Children.data)
            self->Children.base.size = 0;
        return;
    }

    self->Children.base.MoveItems(self->Children.data, uiIndex, uiIndex + 1, self->Children.base.size - uiIndex - 1, sizeof(TESQuest_1407f4ec0*));
    --self->Children.base.size;
}
}   // namespace f4m_1407f4ec0

// @f4 0x1407f4f40
// BGSStoryManagerQuestNode::GetQuestFlag   bgsstorymanagerquestnode.cpp:400
namespace f4m_1407f4f50 {
// src: RTTI (class key)
class TESQuest;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the quest-flags hash table.  src: reasoned (key, value, next: 24 bytes)
struct QuestFlagsEntry {
    const TESQuest* key;
    uint32_t value;
    QuestFlagsEntry* next;
};

// A hash table from quest to its flags.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct QuestFlagsMap {
    QuestFlagsEntry* Find(const TESQuest* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        QuestFlagsEntry* entry = &entries[hash & (capacity - 1)];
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
    QuestFlagsEntry* sentinel;
    uint64_t pad20;
    QuestFlagsEntry* entries;
};

// A story manager node that holds a list of quests.  src: RTTI
class BGSStoryManagerQuestNode {
public:
    // The flags this node keeps for a quest, or 0.  src: modding community (Buffout 4 PDB)
    __forceinline uint32_t GetQuestFlags(TESQuest* quest) const
    {
        uint32_t result = 0;
        QuestFlagsEntry* entry = questFlags.Find(quest);
        if (entry) {
            result = entry->value;
        }
        return result;
    }

    bool GetQuestFlag(TESQuest* quest, uint32_t flag) const;

    uint8_t pad000[0x60];
    QuestFlagsMap questFlags;  // src: reasoned (the table at +0x60)
};

// Whether this node has flag (a bit number) set for a quest.  src: modding community (Buffout 4 PDB)
bool BGSStoryManagerQuestNode::GetQuestFlag(TESQuest* quest, uint32_t flag) const
{
    return (GetQuestFlags(quest) & (1 << flag)) ? true : false;
}
}   // namespace f4m_1407f4f50

// @f4 0x1407f4fe0
// BGSStoryManagerQuestNode::SetQuestFlag   bgsstorymanagerquestnode.cpp:408
namespace f4m_1407f4ff0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == this->m_sentinel) {
                            if (prev)
                                prev->next = this->m_sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != this->m_sentinel);
            }
        }
    }
};

class TESQuest;

typedef BSTScatterTableTraits<TESQuest*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<TESQuest*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    QuestFlagsTraits;

// src: PC_PDB_2019 (BSTHashMap<TESQuest*, uint32_t, BSTDefaultScatterTable>; layout from the code)
struct QuestFlagsMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<QuestFlagsTraits> m_table;      // 08
};

// src: PC_PDB_2019
class BGSStoryManagerQuestNode
{
public:
    void SetQuestFlag(TESQuest* apQuest, uint32_t aiFlag, bool abVal);

    uint8_t pad00[0x60];                            // BGSStoryManagerNodeBase, Children
    QuestFlagsMap PerQuestFlags;                    // 60
};

// src: PC_PDB_2019 0x1407f4ff0
void BGSStoryManagerQuestNode::SetQuestFlag(TESQuest* apQuest, uint32_t aiFlag, bool abVal)
{
    uint32_t iflags = 0;
    PerQuestFlags.m_table.GetAt(apQuest, iflags);
    if (abVal)
        iflags |= 1 << aiFlag;
    else
        iflags &= ~(1 << aiFlag);
    PerQuestFlags.m_table.SetAt(apQuest, iflags);
}
}   // namespace f4m_1407f4ff0

// @f4 0x1407f5110
// BGSStoryManagerQuestNode::GetQuestFlags   bgsstorymanagerquestnode.cpp:599
namespace f4m_1407f5120 {
// src: RTTI (class key)
class TESQuest;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the quest-flags hash table.  src: reasoned (key, value, next: 24 bytes)
struct QuestFlagsEntry {
    const TESQuest* key;
    uint32_t value;
    QuestFlagsEntry* next;
};

// A hash table from quest to its flags.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct QuestFlagsMap {
    QuestFlagsEntry* Find(const TESQuest* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        QuestFlagsEntry* entry = &entries[hash & (capacity - 1)];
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
    QuestFlagsEntry* sentinel;
    uint64_t pad20;
    QuestFlagsEntry* entries;
};

// A story manager node that holds a list of quests.  src: RTTI
class BGSStoryManagerQuestNode {
public:
    uint32_t GetQuestFlags(TESQuest* quest) const;

    uint8_t pad000[0x60];
    QuestFlagsMap questFlags;  // src: reasoned (the table at +0x60)
};

// The flags this node keeps for a quest, or 0.  src: modding community (Buffout 4 PDB)
uint32_t BGSStoryManagerQuestNode::GetQuestFlags(TESQuest* quest) const
{
    uint32_t result = 0;
    QuestFlagsEntry* entry = questFlags.Find(quest);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1407f5120

// @f4 0x1407f5430
// BGSStoryManagerQuestNode::GetChild   bgsstorymanagerquestnode.cpp:423
namespace f4m_1407f5440 {
// BGSStoryManagerQuestNode_GetChild: returns entry a_index of the pointer array whose data is at +0x48.
// src: reasoned (name unknown)
struct Object_1407f5440 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    void**   data;  // 48

    void* BGSStoryManagerQuestNode_GetChild(uint32_t a_index);
};

void* Object_1407f5440::BGSStoryManagerQuestNode_GetChild(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_1407f5440

// @f4 0x1407f5450
// BGSStoryManagerQuestNode::ClearData   bgsstorymanagerquestnode.cpp:64
namespace f4m_1407f5460 {
class TESQuest;

template <class Value> struct QuestStateEntry {
    TESQuest* quest;
    Value value;
    QuestStateEntry* next;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor(TESQuest**, unsigned int*);
extern "C" void BSTScatterTableKernel_NoOpFunctor_2(TESQuest**, float*);

template <class Value> struct QuestStateTable {
    char allocatorState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    QuestStateEntry<Value>* sentinel;
    char storageState[8];
    QuestStateEntry<Value>* entries;

    void Clear(void (*release)(TESQuest**, Value*)) {
        if (entries) {
            QuestStateEntry<Value>* entry = entries;
            unsigned int remaining = capacity;
            while (remaining) {
                --remaining;
                if (entry->next) {
                    release(&entry->quest, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeIndex = capacity;
    }
};

struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class BGSStoryManagerNodeBase {
public:
    virtual void ClearData();

protected:
    char formState[0x34];
    unsigned int nodeFlags;
    char nodeState[8];
};

class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase {
    QuestArray quests;
    QuestStateTable<unsigned int> questFlags;
    QuestStateTable<float> questResetHours;
    unsigned int nextQuestIndex;

public:
    virtual void ClearData();
};

// src: PC_PDB_2019 0x1407f5460
void BGSStoryManagerQuestNode::ClearData() {
    nextQuestIndex = 1;
    BGSStoryManagerNodeBase::ClearData();
    quests.Clear();
    questResetHours.Clear(BSTScatterTableKernel_NoOpFunctor_2);
    questFlags.Clear(BSTScatterTableKernel_NoOpFunctor);
    nodeFlags |= 0x20000;
}
}   // namespace f4m_1407f5460

// @f4 0x1407f5540
// BGSStoryManagerQuestNode::Load   bgsstorymanagerquestnode.cpp:75
namespace f4m_1407f5550 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407f5550Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;
class TESQuest;

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_FNAM = 0x4d414e46,
    CHUNK_HNAM = 0x4d414e48,
    CHUNK_MNAM = 0x4d414e4d,
    CHUNK_QNAM = 0x4d414e51,
    CHUNK_RNAM = 0x4d414e52
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile members)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);
};

// src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aData, unsigned int auiSeed);
}

// A form.  src: PC_PDB_2019 TESForm (layout), f4decomp_symbols.json (members)
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aruiFormID, TESFile* apFile);

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// LoadFormChunks: reads the chunks every chunked form has.  src: f4decomp_symbols.json 0x1407f1e10
bool BGSStoryManagerNodeBase_Load(TESForm* apForm, TESFile* apFile);

struct NoOpPreviousValueFunctor {
};

struct Unknown1407f5550FlagEntry;
struct Unknown1407f5550HoursEntry;
class Unknown1407f5550FlagTable;
class Unknown1407f5550HoursTable;

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> and BSTScatterTableBase<...>::Rehash of the
// BSTHashMap<TESQuest*, unsigned int> and BSTHashMap<TESQuest*, float> tables.
// src: f4decomp_symbols.json 0x1407f6a10, 0x1407f7fa0, 0x1407f6b80, 0x1407f80b0
bool BSTScatterTableKernel_SetAt(Unknown1407f5550FlagTable* table, Unknown1407f5550FlagEntry* apTable, unsigned int auiHashValue, TESQuest* const& aKey,
                   const unsigned int& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
void BSTScatterTableBase_Rehash(Unknown1407f5550FlagTable* table);
bool BSTScatterTableKernel_SetAt_2(Unknown1407f5550HoursTable* table, Unknown1407f5550HoursEntry* apTable, unsigned int auiHashValue, TESQuest* const& aKey,
                   const float& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
void BSTScatterTableBase_Rehash_2(Unknown1407f5550HoursTable* table);

// A BSTDefaultScatterTable<TESQuest*, unsigned int>.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown1407f5550FlagTable {
public:
    void Insert(TESQuest* aKey, const unsigned int& aValue, NoOpPreviousValueFunctor& handler)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(aKey), 0);
        unsigned int hash = crc;
        while (!BSTScatterTableKernel_SetAt(this, pTable, hash, aKey, aValue, handler)) {
            BSTScatterTableBase_Rehash(this);
        }
    }

    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t unk14;
    uint64_t unk18;
    Unknown1407f5550FlagEntry* pTable;
};

// A BSTDefaultScatterTable<TESQuest*, float>.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown1407f5550HoursTable {
public:
    void Insert(TESQuest* aKey, const float& aValue, NoOpPreviousValueFunctor& handler)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(aKey), 0);
        unsigned int hash = crc;
        while (!BSTScatterTableKernel_SetAt_2(this, pTable, hash, aKey, aValue, handler)) {
            BSTScatterTableBase_Rehash_2(this);
        }
    }

    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t unk14;
    uint64_t unk18;
    Unknown1407f5550HoursEntry* pTable;
};

// A BSTHashMap<TESQuest*, unsigned int>: its traits and its table.  src: PC_PDB_2019 (BSTHashMapBase layout)
struct Unknown1407f5550FlagMap {
    uint64_t traits;
    Unknown1407f5550FlagTable table;
};

// A BSTHashMap<TESQuest*, float>: its traits and its table.  src: PC_PDB_2019 (BSTHashMapBase layout)
struct Unknown1407f5550HoursMap {
    uint64_t traits;
    Unknown1407f5550HoursTable table;
};

// A BSTArray<TESQuest*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1407f5550QuestArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(TESQuest* const& item)
    {
        Unknown1407f5550Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESQuest*));
        functor.vtable = DAT_142c496c8;
        TESQuest** slot = static_cast<TESQuest**>(data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

// A form of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerTreeForm
class BGSStoryManagerTreeForm : public TESForm {
public:
    uint32_t iLastVisitorID;
};

class BGSStoryManagerBranchNode;

// The condition list of a form.  src: PC_PDB_2019 TESCondition
class TESCondition {
public:
    void* pHead;
};

// A node of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerNodeBase
class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    BGSStoryManagerBranchNode* pParent;
    BGSStoryManagerNodeBase* pPrevSibling;
    uint32_t iMaxQuests;
    uint32_t iFlags;
    TESCondition Conditions;
};

// The array of last run times of a quest node.  src: PC_PDB_2019 (BSTArray<float> layout)
class Unknown1407f5550FloatArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A story manager node that starts quests.  src: PC_PDB_2019 BGSStoryManagerQuestNode
class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase {
public:
    virtual bool Load(TESFile* apFile);

    Unknown1407f5550QuestArray Children;
    Unknown1407f5550FlagMap PerQuestFlags;
    Unknown1407f5550HoursMap PerQuestHoursUntilReset;
    uint32_t uiNumQuestsToStart;
    Unknown1407f5550FloatArray ChildrenLastRunA;
};

// Reads the node: the number of quests to start, the default reset time, and per quest its flags and reset time.
// src: PC_PDB_2019 0x1407f5550
bool BGSStoryManagerQuestNode::Load(TESFile* apFile)
{
    NoOpPreviousValueFunctor handler;
    if (!BGSStoryManagerNodeBase_Load(this, apFile)) {
        return false;
    }
    if (apFile->GetTESChunk() == CHUNK_MNAM) {
        apFile->GetChunkData(&uiNumQuestsToStart, 4);
        apFile->NextChunk();
    }
    if (apFile->GetTESChunk() == CHUNK_HNAM) {
        float fhours = 0.0f;
        apFile->GetChunkData(&fhours, 4);
        PerQuestHoursUntilReset.table.Insert(nullptr, fhours, handler);
        apFile->NextChunk();
    }
    if (apFile->GetTESChunk() == CHUNK_QNAM) {
        uint32_t iquestCount = 0;
        apFile->GetChunkData(&iquestCount, 4);
        apFile->NextChunk();
        for (uint32_t i = 0; i < iquestCount; ++i) {
            uint32_t id = 0;
            apFile->GetChunkData(&id, 4);
            apFile->NextChunk();
            AddCompileIndex(id, GetFile(-1));
            Children.Add(reinterpret_cast<TESQuest*>(static_cast<uintptr_t>(id)));
            if (apFile->GetTESChunk() == CHUNK_FNAM) {
                uint32_t iflags = 0;
                apFile->GetChunkData(&iflags, 4);
                apFile->NextChunk();
                PerQuestFlags.table.Insert(reinterpret_cast<TESQuest*>(static_cast<uintptr_t>(id)), iflags, handler);
                if (iflags & 1) {
                    PerQuestHoursUntilReset.table.Insert(reinterpret_cast<TESQuest*>(static_cast<uintptr_t>(id)), 24.0f, handler);
                }
            }
            if (apFile->GetTESChunk() == CHUNK_RNAM) {
                float ftime = 0.0f;
                apFile->GetChunkData(&ftime, 4);
                apFile->NextChunk();
                PerQuestHoursUntilReset.table.Insert(reinterpret_cast<TESQuest*>(static_cast<uintptr_t>(id)), ftime, handler);
            }
        }
    }
    return true;
}
}   // namespace f4m_1407f5550

// @f4 0x1407f5f70
// BGSStoryManagerQuestNode::AcceptVisitor   bgsstorymanagerquestnode.cpp:417
namespace f4m_1407f5f80 {
class FUN_1407f5f80_Visitor
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Visit(void* object, bool flag); // 0x10
};

// Reasoned: presents this object to a visitor (with the flag set).
struct FUN_1407f5f80_Object
{
    void BGSStoryManagerQuestNode_AcceptVisitor(FUN_1407f5f80_Visitor* visitor);
};

void FUN_1407f5f80_Object::BGSStoryManagerQuestNode_AcceptVisitor(FUN_1407f5f80_Visitor* visitor)
{
    visitor->Visit(this, true);
}
}   // namespace f4m_1407f5f80

// @f4 0x1407f5f90
// BGSStoryManagerQuestNode::GetQuestsStarted   bgsstorymanagerquestnode.cpp:461
namespace f4m_1407f5fa0 {
extern uint64_t DAT_1458d0778;

int BGSStoryManagerQuestNode_GetQuestsStarted(int64_t argument1)

{
  int64_t value1;
  uint32_t value2;
  uint32_t value3;
  uint64_t value4;
  int value5;
  int64_t *value6;
  int64_t value7;
  
  value5 = 0;
  if (*(uint32_t *)(argument1 + 0x58) != 0) {
    value6 = *(int64_t **)(argument1 + 0x48);
    value4 = (uint64_t)*(uint32_t *)(argument1 + 0x58);
    do {
      value1 = *value6;
      value2 = 0xffffffff;
      value3 = 0;
      if (*(uint32_t *)(DAT_1458d0778 + 0x68) == 0) {
finish:
        value2 = 0xffffffff;
        value3 = 0;
        if (*(uint32_t *)(DAT_1458d0778 + 0x50) != 0) {
          value7 = 0;
          do {
            if (value2 != 0xffffffff) goto done;
            if (*(int64_t *)(value7 + *(int64_t *)(DAT_1458d0778 + 0x40)) == value1) {
              value2 = value3;
            }
            value3 = value3 + 1;
            value7 = value7 + 8;
          } while (value3 < *(uint32_t *)(DAT_1458d0778 + 0x50));
          if (value2 != 0xffffffff) goto done;
        }
        value2 = 0xffffffff;
        value3 = 0;
        if (*(uint32_t *)(DAT_1458d0778 + 0x80) != 0) {
          value7 = 0;
          do {
            if (value2 != 0xffffffff) goto done;
            if (*(int64_t *)(value7 + *(int64_t *)(DAT_1458d0778 + 0x70)) == value1) {
              value2 = value3;
            }
            value3 = value3 + 1;
            value7 = value7 + 8;
          } while (value3 < *(uint32_t *)(DAT_1458d0778 + 0x80));
          if (value2 != 0xffffffff) goto done;
        }
      }
      else {
        value7 = 0;
        do {
          if (value2 != 0xffffffff) goto done;
          if (*(int64_t *)(value7 + *(int64_t *)(DAT_1458d0778 + 0x58)) == value1) {
            value2 = value3;
          }
          value3 = value3 + 1;
          value7 = value7 + 8;
        } while (value3 < *(uint32_t *)(DAT_1458d0778 + 0x68));
        if (value2 == 0xffffffff) goto finish;
done:
        value5 = value5 + 1;
      }
      value6 = value6 + 1;
      value4 = value4 - 1;
    } while (value4 != 0);
  }
  return value5;
}
}   // namespace f4m_1407f5fa0

// @f4 0x1407f63e0
// BGSStoryManagerQuestNode::Revert   bgsstorymanagerquestnode.cpp:474
namespace f4m_1407f63f0 {
// Reverts the quest node: the last-run time of each child quest goes back to zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// A BSTArray's layout over the shared headers: its heap block, then its element count.
template <class T>
class BSTArray
{
public:
    uint32_t size() const { return base.size; }
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESQuest;

// src: RTTI (BGSLoadFormBuffer)
class BGSLoadFormBuffer;

// src: RTTI (BGSStoryManagerQuestNode; bases BGSStoryManagerNodeBase, BGSStoryManagerTreeForm, TESForm); members
// after CommonLibF4 BGSStoryManagerTreeForm.h
class BGSStoryManagerQuestNode
{
public:
    virtual ~BGSStoryManagerQuestNode();
    void BGSStoryManagerQuestNode_Revert(BGSLoadFormBuffer* buffer);   // the node's Revert

    unsigned char unknown008[0x40];
    BSTArray<TESQuest*> children;       // 048
    unsigned char unknown060[0x68];     // perQuestFlags, perQuestHoursUntilReset, numQuestsToStart
    BSTArray<float> childrenLastRun;    // 0C8
};

void BGSStoryManagerQuestNode::BGSStoryManagerQuestNode_Revert(BGSLoadFormBuffer* buffer)
{
    for (uint32_t i = 0; i < children.size(); ++i)
        childrenLastRun[i] = 0.0f;
}
}   // namespace f4m_1407f63f0

// @f4 0x1407f6410
// BGSStoryManagerQuestNode::SaveGame   bgsstorymanagerquestnode.cpp:482
namespace f4m_1407f6420 {
// src: PC_PDB_2019 0x1407f6420 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

class TESQuest;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, both SaveData overloads used
// here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (0x140043fe0, 0x1400088c0, 0x1400086d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: element access and the count)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    uint32_t GetSize() const { return size; }
};

// src: PDB 1.10.155 (SaveGame); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    uint8_t unknown008[0x18];
};

class BGSStoryManagerTreeForm : public TESForm
{
private:
    uint8_t unknown020[0x8];
};

class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm
{
private:
    uint8_t unknown028[0x20];
};

// src: PDB 1.10.155 (base, members, SaveGame)
class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSTArray<TESQuest*, BSTArrayHeapAllocator> Children;
    uint8_t unknown060[0x68];
    BSTArray<float, BSTArrayHeapAllocator> ChildrenLastRunA;
};

// Saves the node, then the number of quests under it and, for each, when it last ran. The metadata argument is
// unused by these writes and the game's code shows no value for it: written 0.
void BGSStoryManagerQuestNode::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    BGSStoryManagerNodeBase::SaveGame(apSaveGameBuffer);

    unsigned int uisize = Children.GetSize();
    apSaveGameBuffer->SaveData(&uisize, sizeof(uisize), 0);
    for (unsigned int i = 0; i < uisize; ++i)
        apSaveGameBuffer->SaveData(&ChildrenLastRunA[i], sizeof(float), 0);
}
}   // namespace f4m_1407f6420

// @f4 0x1407f64d0
// BGSStoryManagerQuestNode::LoadGame   bgsstorymanagerquestnode.cpp:493
namespace f4m_1407f64e0 {
extern "C" void TESForm_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t size, uint32_t count);

struct Cls_1407f64e0 {
    uint8_t unk00[0x58];
    uint32_t unk58;
    uint8_t unk5c[0x6c];
    float* unk_c8;
};

extern "C" void BGSStoryManagerQuestNode_LoadGame(Cls_1407f64e0* self, void* stream)
{
    TESForm_LoadGame(self);
    uint32_t count = 0;
    float value = 0.0f;
    BGSLoadGameBuffer_LoadDataEndian(stream, &count, 4, 4);
    uint32_t i = 0;
    if (count > 0) {
        do {
            BGSLoadGameBuffer_LoadDataEndian(stream, &value, 4, 4);
            if (i < self->unk58) {
                self->unk_c8[i] = value;
            }
            ++i;
        } while (i < count);
    }
}
}   // namespace f4m_1407f64e0

// @f4 0x1407f6570
// <lambda_44efb4e8b7445be89bbc55f80f8337f0>::operator()   bgsbasealias.h:166
namespace f4m_1407f6580 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_44efb4e8_op_call: notify the optional object, then report success.
int lambda_44efb4e8_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_1407f6580

// @f4 0x1407f65a0
// <lambda_44efb4e8b7445be89bbc55f80f8337f0>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1407f65b0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_44efb4e8(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1407f65b0

// @f4 0x1407f65d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQu   bstscattertable.h:606
namespace f4m_1407f65e0 {
struct ScatterTableEntry1407f65e0
{
    uint64_t key;
    uint32_t value;
    ScatterTableEntry1407f65e0* next;
};

struct ScatterTable1407f65e0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1407f65e0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_1407f65e0(ScatterTable1407f65e0* table, ScatterTableEntry1407f65e0* entries, uint32_t hash, const uint64_t* key, uint32_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1407f65e0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1407f65e0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1407f65e0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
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
}   // namespace f4m_1407f65e0

// @f4 0x1407f66a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,f   bstscattertable.h:606
namespace f4m_1407f66b0 {
class TESQuest;

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    // Copies the removed value out through the caller's pointer.
    struct AlwaysMatchExtractValueFunctor
    {
        value_type* pValue;
        bool operator()(const value_type& aValue)
        {
            *pValue = aValue;
            return true;
        }
    };

    template <class Predicate>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey,
                             Predicate& arFunctor);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
template <class Predicate>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue,
                                                        const key_type& arKey, Predicate& arFunctor)
{
    bool removed = false;
    if (apTable) {
        entry_type* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry->pNext) {
            entry_type* previous = 0;
            do {
                if (entry->key == arKey) {
                    removed = arFunctor(entry->value);
                    if (removed) {
                        entry_type* next = entry->pNext;
                        if (next == pTerminator) {
                            if (previous)
                                previous->pNext = pTerminator;
                            entry->pNext = 0;
                        } else {
                            entry->pNext = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->pNext = 0;
                        }
                        ++uiFree;
                        break;
                    }
                    entry = pTerminator;
                } else {
                    previous = entry;
                    entry = entry->pNext;
                }
            } while (entry != pTerminator && !removed);
        }
    }
    return removed;
}

typedef BSTScatterTableKernel<BSTScatterTableTraits<TESQuest*, float, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESQuest*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest*, float, BSTScatterTableDefaultKVStorage> >, 8> >
    QuestFloatKernel;

// src: PC_PDB_2019 0x1407f66b0
template bool QuestFloatKernel::ConditionalRemoveAt<QuestFloatKernel::AlwaysMatchExtractValueFunctor>(
    QuestFloatKernel::entry_type* apTable, unsigned int auiHashValue, TESQuest* const& arKey,
    QuestFloatKernel::AlwaysMatchExtractValueFunctor& arFunctor);
}   // namespace f4m_1407f66b0

// @f4 0x1407f67b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQu   bstscattertable.h:342
namespace f4m_1407f67c0 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_1407f67c0

// @f4 0x1407f6880
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQues   bstscattertable.h:962
namespace f4m_1407f6890 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1407f6890

// @f4 0x1407f6940
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,flo   bstscattertable.h:962
namespace f4m_1407f6950 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1407f6950

// @f4 0x1407f6a00
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQu   bstscattertable.h:438
namespace f4m_1407f6a10 {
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
}   // namespace f4m_1407f6a10

// @f4 0x1407f6b70
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,f   bstscattertable.h:438
namespace f4m_1407f6b80 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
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
}   // namespace f4m_1407f6b80

// @f4 0x1407f6ce0
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQues   bstscattertable.h:1058
namespace f4m_1407f6cf0 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1407f6cf0

// @f4 0x1407f6d70
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,flo   bstscattertable.h:1058
namespace f4m_1407f6d80 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(void* map, void* table, uint32_t hash, uint64_t* key, uint64_t a3, uint64_t a4);
void BSTScatterTableBase_Rehash_2(void* map);
}

struct Map {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* table;
};

void BSTScatterTableBase_SetAtImpl_2(Map* map, uint64_t* key, uint64_t a3, uint64_t a4)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint32_t h = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->table, h, key, a3, a4)) {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_1407f6d80

// @f4 0x1407f6e00
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::BSTArray<TESQuest *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407f6e10 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407f6e10

// @f4 0x1407f7020
// ConcreteFormFactory<BGSStoryManagerQuestNode,117>::ConcreteFormFactory<BGSStoryManagerQuestNode,117>   tesform.h:206
namespace f4m_1407f7030 {
class TESForm;
class BGSStoryManagerQuestNode;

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
ConcreteFormFactory<BGSStoryManagerQuestNode, 117>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(117, this);
}
}   // namespace f4m_1407f7030

// @f4 0x1407f7140
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::~BSTArray<TESQuest *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407f7150 {
struct TESQuest;  // TESQuest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1407f7150

// @f4 0x1407f7200
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQues   bstscattertable.h:1024
namespace f4m_1407f7210 {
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
}   // namespace f4m_1407f7210

// @f4 0x1407f72c0
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,flo   bstscattertable.h:1024
namespace f4m_1407f72d0 {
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

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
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
}   // namespace f4m_1407f72d0

// @f4 0x1407f73e0
// ConcreteFormFactory<BGSStoryManagerQuestNode,117>::~ConcreteFormFactory<BGSStoryManagerQuestNode,117>   tesform.h:207
namespace f4m_1407f73f0 {
class TESForm;
class BGSStoryManagerQuestNode;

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
ConcreteFormFactory<BGSStoryManagerQuestNode, 117>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(117);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1407f73f0

// @f4 0x1407f7410
// BGSStoryManagerQuestNode::~BGSStoryManagerQuestNode
namespace f4m_1407f7420 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Member68_Object
{
	char data[0x30];
};

struct Member98_Object
{
	char data[0x30];
};

#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40_Object k40;
	BSTArrayHeapAllocator k48;
	unsigned int u58;
	char pad5c[0xc];
	Member68_Object k68;
	Member98_Object k98;
	BSTArrayHeapAllocator kc8;
	unsigned int ud8;
};
#pragma pack(pop)

extern void* DAT_142c56748[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSTScatterTableBase_dtor_2(void*);
void BSTScatterTableBase_dtor(void*);
void BGSStoryManagerNodeBase_ClearData(Object*);
void TESCondition_dtor(void*);
void TESForm_dtor(Object*);

void BGSStoryManagerQuestNode_dtor(Object* apThis)
{
	if (apThis->kc8.data)
	{
	apThis->kc8.Deallocate();
	apThis->ud8 = 0;
	}
	BSTArrayBase_dtor(&apThis->ud8);
	BSTArrayHeapAllocator_dtor(&apThis->kc8);
	BSTScatterTableBase_dtor_2(&apThis->k98);
	BSTScatterTableBase_dtor(&apThis->k68);
	if (apThis->k48.data)
	{
	apThis->k48.Deallocate();
	apThis->u58 = 0;
	}
	BSTArrayBase_dtor(&apThis->u58);
	BSTArrayHeapAllocator_dtor(&apThis->k48);
	apThis->pVtable = DAT_142c56748;
	BGSStoryManagerNodeBase_ClearData(apThis);
	TESCondition_dtor(&apThis->k40);
	TESForm_dtor(apThis);
}
}   // namespace f4m_1407f7420

// @f4 0x1407f7510
// BSTScatterTableEntry<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1407f7520 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1407f7520

// @f4 0x1407f7560
// BSTScatterTableEntry<TESQuest *,float,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1407f7570 {
extern uint32_t DAT_1438cce00;   // pool init state
extern uint8_t DAT_1438cc980[];  // pool
void MemoryManager_UpdateInitState(void* pool, uint32_t* initState);
void MemoryManager_Deallocate(void* pool, void* block, uint32_t flags);

struct PooledEntryHolder {
    ~PooledEntryHolder() { entry = 0; }

    void* unk00;
    void* unk08;
    void* entry;
};

// src: reasoned name (scalar deleting destructor returning the block to the pool)
PooledEntryHolder* BSTScatterTableEntry_scalar_deleting_destructor_2(PooledEntryHolder* holder, uint32_t flags)
{
    holder->~PooledEntryHolder();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, holder, 0);
    }
    return holder;
}
}   // namespace f4m_1407f7570

// @f4 0x1407f75b0
// ConcreteFormFactory<BGSStoryManagerQuestNode,117>::`scalar deleting destructor'
namespace f4m_1407f75c0 {
class BGSStoryManagerQuestNode;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(void* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

template<class Form, uint8_t FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};

class StoryManagerQuestNodeFactory : public ConcreteFormFactory<BGSStoryManagerQuestNode, 0x75>
{
public:
    StoryManagerQuestNodeFactory* ConcreteFormFactory_scalar_deleting_destructor(uint32_t deletionFlags);
};

StoryManagerQuestNodeFactory* StoryManagerQuestNodeFactory::ConcreteFormFactory_scalar_deleting_destructor(uint32_t deletionFlags)
{
    ConcreteFormFactory<BGSStoryManagerQuestNode, 0x75>::~ConcreteFormFactory();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1407f75c0

// @f4 0x1407f7620
// BGSStoryManagerQuestNode::`scalar deleting destructor'
namespace f4m_1407f7630 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSStoryManagerQuestNode_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSStoryManagerQuestNode_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSStoryManagerQuestNode_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407f7630

// @f4 0x1407f7680
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1407f7690 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1407f7690

// @f4 0x1407f76e0
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407f76f0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1407f76f0

// @f4 0x1407f7740
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407f7750 {
struct TESQuest;  // TESQuest

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuest*));
}
}   // namespace f4m_1407f7750

// @f4 0x1407f7780
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1407f7790 {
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
}   // namespace f4m_1407f7790

// @f4 0x1407f77d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,float,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1407f77e0 {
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
}   // namespace f4m_1407f77e0

// @f4 0x1407f7820
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407f7830 {
struct TESQuest;  // TESQuest

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407f7830

// @f4 0x1407f78f0
// ConcreteFormFactory<BGSStoryManagerQuestNode,117>::Create   tesform.h:210
namespace f4m_1407f7900 {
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

class TESForm;

// BGSStoryManagerQuestNode: a form class (0xE0 bytes).
class BGSStoryManagerQuestNode {
public:
    // BGSStoryManagerQuestNode::BGSStoryManagerQuestNode  // src: modding community (Buffout 4 PDB)
    TESForm* BGSStoryManagerQuestNode_ctor();
};

// ConcreteFormFactory<BGSStoryManagerQuestNode, 117>: makes the forms of type 117.
class BGSStoryManagerQuestNodeFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new BGSStoryManagerQuestNode.
TESForm* BGSStoryManagerQuestNodeFormFactory::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0xE0, 0, false);  // sizeof(BGSStoryManagerQuestNode)
    if (memory) {
        return static_cast<BGSStoryManagerQuestNode*>(memory)->BGSStoryManagerQuestNode_ctor();
    }
    return nullptr;
}
}   // namespace f4m_1407f7900

// @f4 0x1407f7940
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1407f7950 {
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
}   // namespace f4m_1407f7950

// @f4 0x1407f7980
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,float,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1407f7990 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1407f7990

// @f4 0x1407f7a20
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQu   bstscattertable.h:301
namespace f4m_1407f7a30 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1407f7a30

// @f4 0x1407f7a80
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,f   bstscattertable.h:301
namespace f4m_1407f7a90 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_3(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1407f7a90

// @f4 0x1407f7ae0
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQues   bstscattertable.h:1133
namespace f4m_1407f7af0 {
struct HandleMap1407f7af0Entry {
    void* key;
    unsigned int value;
    HandleMap1407f7af0Entry* next;
};

struct HandleMap1407f7af0 {
    unsigned int pad00;
    unsigned int capacity;
    char pad08[0x8];
    HandleMap1407f7af0Entry* sentinel;
    char pad18[0x8];
    HandleMap1407f7af0Entry* entries;
};

extern void BSCRC32_GenerateCRC(unsigned int* hash, const void* key, unsigned int seed);

// src: reasoned name (hash lookup that copies the stored value out when the key is present)
bool HandleMap1407f7af0_GetAt(HandleMap1407f7af0* map, void* const* key, unsigned int* value)
{
    unsigned int hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HandleMap1407f7af0Entry* result = 0;
    if (map->entries) {
        HandleMap1407f7af0Entry* e = &map->entries[hash & (map->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == *key) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != map->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        *value = result->value;
    return found;
}
}   // namespace f4m_1407f7af0

// @f4 0x1407f7b80
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,flo   bstscattertable.h:1133
namespace f4m_1407f7b90 {
struct TESQuest;

struct BSTScatterEntry1407f7b90 {
    TESQuest* key;
    uint8_t pad08[0x8];
    BSTScatterEntry1407f7b90* next;
};

struct BSTScatterTable1407f7b90 {
    uint8_t pad00[0x4];
    uint32_t capacity;
    uint8_t pad08[0x8];
    BSTScatterEntry1407f7b90* sentinel;
    uint8_t pad18[0x8];
    BSTScatterEntry1407f7b90* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);

// src: PC_PDB_2019 0x1407f7b90
bool BSTScatterTableBase_GetAtImpl(BSTScatterTable1407f7b90* table, TESQuest* const& aKey, float& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, aKey, 0);
    BSTScatterEntry1407f7b90* result = 0;
    if (table->entries) {
        BSTScatterEntry1407f7b90* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry) {
            if (entry->next) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->sentinel);
            }
        }
    }
    bool found = result != 0;
    if (found)
        aValue = *(float*)&result->pad08[0];
    return found;
}
}   // namespace f4m_1407f7b90

// @f4 0x1407f7c20
// ConcreteFormFactory<BGSStoryManagerQuestNode,117>::GetFormID   tesform.h:219
namespace f4m_1407f7c30 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSStoryManagerQuestNode;

const ENUM_FORM_ID kSMQN = static_cast<ENUM_FORM_ID>(0x75);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSStoryManagerQuestNode, kSMQN>*)
{
    return kSMQN;
}
}   // namespace f4m_1407f7c30

// @f4 0x1407f7c30
// ConcreteFormFactory<BGSStoryManagerQuestNode,117>::GetFormName   tesform.h:215
namespace f4m_1407f7c40 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1407f7c40

// @f4 0x1407f7c40
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQu   bstscattertable.h:236
namespace f4m_1407f7c50 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407f7c50

// @f4 0x1407f7ca0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,f   bstscattertable.h:236
namespace f4m_1407f7cb0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_2(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407f7cb0

// @f4 0x1407f7de0
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_1407f7df0 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_1407f7df0

// @f4 0x1407f7e50
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1407f7e60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1407f7e60

// @f4 0x1407f7e90
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407f7ea0 {
struct TESQuest;  // TESQuest

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESQuestPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESQuest*));
}
}   // namespace f4m_1407f7ea0

// @f4 0x1407f7ec0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQu   bstscattertable.h:148
namespace f4m_1407f7ed0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1407f7ed0

// @f4 0x1407f7ed0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,f   bstscattertable.h:148
namespace f4m_1407f7ee0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1407f7ee0

// @f4 0x1407f7ee0
// BGSStoryManagerQuestNode::QChildCount   bgsstorymanagerquestnode.h:52
namespace f4m_1407f7ef0 {
// Stand-in for the object whose int field at 0x58 is read.
struct UnkObject_1407f7ef0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    int unk58;
};

int BGSStoryManagerQuestNode_QChildCount(UnkObject_1407f7ef0* self)
{
    return self->unk58;
}
}   // namespace f4m_1407f7ef0

// @f4 0x1407f7ef0
// BSTScatterTableDefaultKVStorage<TESQuest *,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_1407f7f00 {
// Returns the object it is given unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* self)
{
    return self;
}
}   // namespace f4m_1407f7f00

// @f4 0x1407f7f00
// BSTScatterTableDefaultKVStorage<TESQuest *,float>::QKey   bstscattertable.h:1615
namespace f4m_1407f7f10 {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* BSTScatterTableDefaultKVStorage_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_1407f7f10

// @f4 0x1407f7f10
// BSTScatterTableEntry<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1407f7f20 {
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1407f7f20

// @f4 0x1407f7f20
// BSTScatterTableEntry<TESQuest *,float,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1407f7f30 {
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_1407f7f30

// @f4 0x1407f7f30
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQu   bstscattertable.h:163
namespace f4m_1407f7f40 {
// src: reasoned name

extern unsigned char DAT_14374b018[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_14374b018;
}
}   // namespace f4m_1407f7f40

// @f4 0x1407f7f40
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,f   bstscattertable.h:163
namespace f4m_1407f7f50 {
// src: reasoned name

extern unsigned char DAT_14374b01c[];

void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return DAT_14374b01c;
}
}   // namespace f4m_1407f7f50

// @f4 0x1407f7f50
// BSTScatterTableDefaultKVStorage<TESQuest *,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_1407f7f60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f7f60

// @f4 0x1407f7f60
// BSTScatterTableDefaultKVStorage<TESQuest *,float>::QValue   bstscattertable.h:1616
namespace f4m_1407f7f70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f7f70

// @f4 0x1407f7f70
// BSTScatterTableEntry<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1407f7f80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f7f80

// @f4 0x1407f7f80
// BSTScatterTableEntry<TESQuest *,float,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1407f7f90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f7f90

// @f4 0x1407f7f90
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQues   bstscattertable.h:916
namespace f4m_1407f7fa0 {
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
extern "C" void BSTScatterTableKernel_SetAt_3(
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
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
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
                BSTScatterTableKernel_SetAt_3(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407f7fa0

// @f4 0x1407f80a0
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,flo   bstscattertable.h:916
namespace f4m_1407f80b0 {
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
extern "C" void BSTScatterTableKernel_SetAt_4(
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
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407f80b0

// @f4 0x1407f81b0
// BSTArray<TESQuest *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1407f81c0 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407f81c0

// @f4 0x1407f8210
// BSTHashMapBase<BSTHashMapTraits<TESQuest *,unsigned int,BSTDefaultScatterTable<TESQuest *,unsigned int> > >::RemoveAt   bsthashmap.h:228
namespace f4m_1407f8220 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1407f8220
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_1407f8220
{
	void*           vtbl;   // 00
	Table_1407f8220 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_1407f8220::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_1407f8220* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_1407f8220

// @f4 0x1407f8270
// BSTHashMapBase<BSTHashMapTraits<TESQuest *,float,BSTDefaultScatterTable<TESQuest *,float> > >::RemoveAt   bsthashmap.h:228
namespace f4m_1407f8280 {
// BSTHashMapBase_RemoveAt_2: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1407f8280
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_1407f8280
{
	void*           vtbl;   // 00
	Table_1407f8280 table;  // 08

	void BSTHashMapBase_RemoveAt_2(void* const& a_key, void* a_value);
};
void Owner_1407f8280::BSTHashMapBase_RemoveAt_2(void* const& a_key, void* a_value)
{
	Table_1407f8280* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_1407f8280

// @f4 0x1407f82d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQu   bstscattertable.h:681
namespace f4m_1407f82e0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_1407f82e0

// @f4 0x1407f8300
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,f   bstscattertable.h:681
namespace f4m_1407f8310 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_2(a, b, c, d, &value);
}
}   // namespace f4m_1407f8310

// @f4 0x1407f8330
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQues   bstscattertable.h:1150
namespace f4m_1407f8340 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1407f8340
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_1407f8340::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_1407f8340* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_1407f8340

// @f4 0x1407f8390
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,flo   bstscattertable.h:1150
namespace f4m_1407f83a0 {
struct ScatterEntry
{
    const char* key;
    uint32_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* buckets;

    bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterEntry* storage, uint32_t hash, const char* const& key,
                       uint32_t* const& removedValue);
    bool BSTScatterTableBase_RemoveAtImpl_2(const char* const& key, uint32_t* removedValue);
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);

bool ScatterTable::BSTScatterTableBase_RemoveAtImpl_2(const char* const& key, uint32_t* removedValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);

    uint32_t* const output = removedValue;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(buckets, hash, key, output);
}
}   // namespace f4m_1407f83a0

// @f4 0x1407f8420
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQu   bstscattertable.h:370
namespace f4m_1407f8430 {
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

bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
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
}   // namespace f4m_1407f8430

// @f4 0x1407f8570
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,f   bstscattertable.h:370
namespace f4m_1407f8580 {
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
    bool BSTScatterTableKernel_SetAt_4(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_4(Entry* entries, uint32_t hash, const Entry* entry) {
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
}   // namespace f4m_1407f8580

// @f4 0x1407f86c0
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQues   bstscattertable.h:1077
namespace f4m_1407f86d0 {
struct HashMap_1407f86d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1407f86d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1407f86d0* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_1407f86d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1407f86d0

// @f4 0x1407f8750
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,flo   bstscattertable.h:1077
namespace f4m_1407f8760 {
struct HashMap_1407f8760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1407f8760* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1407f8760* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_1407f8760* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1407f8760

// @f4 0x142a6b3f0
// `anonymous namespace'::`dynamic initializer for 'sSMQuestNodeFactory''   bgsstorymanagerquestnode.cpp:31
namespace f4m_142a6b400 {
extern unsigned char sSMQuestNodeFactory_f[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sSMQuestNodeFactory();

void init_sSMQuestNodeFactory()
{
    IFormFactory_RegisterFormFactory(0x75, sSMQuestNodeFactory_f);
    atexit_f(destroy_sSMQuestNodeFactory);
}
}   // namespace f4m_142a6b400
