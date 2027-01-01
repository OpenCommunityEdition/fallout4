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
