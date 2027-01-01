#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <string.h>
#include "BSFixedString.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x1402deb60
// BGSSoundTagSet::BGSSoundTagSet   bgssoundtagset.cpp:26
namespace f4m_1402deb70 {
extern char DAT_1436e1180;

#pragma pack(push, 1)
// Stand-in for the base class; its constructor is TESForm_ctor.
class BGSSoundTagBase_FUN_140151e30
{
public:
    BGSSoundTagBase_FUN_140151e30() throw();
    virtual ~BGSSoundTagBase_FUN_140151e30();

    char pad08[0x1a - 0x8];
    uint8_t flags;              // 0x1a
    char pad1b[0x2c - 0x1b];
};

struct SoundTagData_1402deb70
{
    uint64_t field2c;           // 0x2c
    uint32_t field34;           // 0x34
    void* field38;              // 0x38
    char pad40[8];
    uint64_t field48;           // 0x48

    SoundTagData_1402deb70() throw() : field2c(0), field34(0), field38(&DAT_1436e1180), field48(0) {}
};

// src: RTTI (class name)
class BGSSoundTagSet : public BGSSoundTagBase_FUN_140151e30
{
public:
    BGSSoundTagSet() throw();
    virtual ~BGSSoundTagSet();

    SoundTagData_1402deb70 data;
};
#pragma pack(pop)

BGSSoundTagSet::BGSSoundTagSet() throw()
{
    flags = 0x99;
}
}   // namespace f4m_1402deb70

// @f4 0x1402debb0
// BGSSoundTagSet::~BGSSoundTagSet   bgssoundtagset.cpp:32
namespace f4m_1402debc0 {
extern const void* const DAT_142c6dd18[];
extern void BSTScatterTableBase_dtor(void*);
extern void TESForm_dtor(void*);

// src: REASONED uses the class dispatch identified by RTTI, then destroys the member and base in order.
void DestroyBGSSoundTagSet(uint8_t* object) {
    *reinterpret_cast<const void* const**>(object) = DAT_142c6dd18;
    BSTScatterTableBase_dtor(object + 0x28);
    TESForm_dtor(object);
}
}   // namespace f4m_1402debc0

// @f4 0x1402debe0
// BGSSoundTagSet::LookupTag   bgssoundtagset.cpp:134
namespace f4m_1402debf0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1402debf0 { uint64_t key; void* value; Entry_1402debf0* next; };

struct Table_1402debf0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1402debf0* sentinel;
    uint8_t pad18[0x8];
    Entry_1402debf0* entries;

    __forceinline Entry_1402debf0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1402debf0* result = 0;
        if (entries) {
            Entry_1402debf0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1402debf0 {
    uint8_t pad0[0x28];
    Table_1402debf0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1402debf0(Owner_1402debf0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1402debf0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1402debf0

// @f4 0x1402dec70
// BGSSoundTagSet::Load   bgssoundtagset.cpp:72
namespace f4m_1402dec80 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_TNAM = 0x4D414E54,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, size_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString* BSFixedString_ctor();                               // constructor (empty)
    BSFixedString* BSFixedString_ctor_2(const BSFixedString& arOther);   // copy constructor
    void BSFixedString_dtor();                                         // destructor
    BSFixedString& BSFixedString_op_shift_left(const char* apString);           // operator=(const char*)

    const char* m_data;
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

class BGSSoundDescriptorForm;

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>)
struct SoundTagEntry
{
    BSFixedString key;                  // 00
    BGSSoundDescriptorForm* value;      // 08
    SoundTagEntry* next;                // 10
};

// src: PC_PDB_2019 (BSTScatterTableBase of the BSTHashMap; layout from the code)
struct SoundTagTable
{
    void BSTScatterTableBase_Rehash();                                         // Rehash (grows the table)

    static uint32_t CalcHash(const BSFixedString& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.m_data, 0);
        return hash;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    SoundTagEntry* GetFreeEntry(SoundTagEntry* apEntries)
    {
        SoundTagEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                SoundTagEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            m_freeCount = freeCount - 1;
        }
        return free;
    }

    // BSTScatterTable insert (or assign), inlined.  src: reasoned name
    __forceinline void Insert(const BSFixedString& arKey, BGSSoundDescriptorForm* apValue)
    {
        const uint32_t hash = CalcHash(arKey);
        for (;;) {
            SoundTagEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                SoundTagEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    SoundTagEntry* sentinel = m_sentinel;
                    entry->key.BSFixedString_ctor_2(arKey);
                    entry->value = apValue;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                SoundTagEntry* iter = entry;
                do {
                    if (iter->key.m_data == arKey.m_data) {
                        iter->value = apValue;
                        return;
                    }
                    iter = iter->next;
                } while (iter != m_sentinel);
                SoundTagEntry* free = GetFreeEntry(entries);
                if (free) {
                    SoundTagEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        SoundTagEntry* next = entry->next;
                        free->key.BSFixedString_ctor_2(arKey);
                        free->value = apValue;
                        free->next = next;
                        entry->next = free;
                    } else {
                        SoundTagEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(SoundTagEntry), entry, sizeof(SoundTagEntry));
                        prev->next = free;
                        SoundTagEntry* sentinel = m_sentinel;
                        entry->key.BSFixedString_ctor_2(arKey);
                        entry->value = apValue;
                        entry->next = sentinel;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    SoundTagEntry* m_sentinel;      // 10
    uint8_t pad18[0x20 - 0x18];
    SoundTagEntry* m_entries;       // 20
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, BGSSoundDescriptorForm*, BSTDefaultScatterTable>)
struct SoundTagMap
{
    uint8_t pad00[0x08];
    SoundTagTable m_table;          // 08
};

// One TNAM chunk: the descriptor's form ID followed by the tag string.  src: reasoned name
struct SoundTagHelper
{
    BSFixedString tag;              // 00
    uint32_t uiDescriptorFormID;    // 08
};

// src: PC_PDB_2019
class BGSSoundTagSet : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    SoundTagMap SoundTags;          // 20
};

// src: PC_PDB_2019 (BGSSoundTagSet::Load)
bool BGSSoundTagSet::Load(TESFile* file)
{
    TESForm_LoadForm(file);
    TESForm_SetInitialized(false);
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_TNAM: {
            SoundTagHelper helper;
            helper.tag.BSFixedString_ctor();
            const uint32_t size = file->m_chunkSize;
            helper.uiDescriptorFormID = 0;
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(size, 8);
            char* data = buffer.m_data;
            file->TESFile_GetChunkData_2(data, size);
            memcpy_s(&helper.uiDescriptorFormID, sizeof(helper.uiDescriptorFormID), data, sizeof(helper.uiDescriptorFormID));
            helper.tag.BSFixedString_op_shift_left(data + 4);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            SoundTags.m_table.Insert(helper.tag, (BGSSoundDescriptorForm*)(uintptr_t)helper.uiDescriptorFormID);
            helper.tag.BSFixedString_dtor();
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    return true;
}
}   // namespace f4m_1402dec80

// @f4 0x1402df050
// BGSSoundTagSet::InitItemImpl   bgssoundtagset.cpp:105
namespace f4m_1402df060 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

class TESFile;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    TESFile* GetFile(int32_t aiIndex);
    void SetInitialized(bool abInitialized);

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint8_t pad14[0x20 - 0x14];
};

class BGSSoundDescriptorForm;

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(uint32_t auiFormID);
}

// Exchanges two values.  src: reasoned name
template <class T>
inline void BSTSwap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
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
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.pData, 0);
        return hash;
    }

    uint32_t size() const { return m_capacity - m_freeCount; }

    // Exchanges the contents (allocator excluded) with another table.  src: reasoned name
    void swap(BSTScatterTableBase& arOther)
    {
        BSTSwap(m_capacity, arOther.m_capacity);
        BSTSwap(m_freeCount, arOther.m_freeCount);
        BSTSwap(m_freeIndex, arOther.m_freeIndex);
        BSTSwap(m_sentinel, arOther.m_sentinel);
        BSTSwap(m_entries, arOther.m_entries);
    }

    // BSTScatterTable iterator: skips the free entries.  src: reasoned name
    struct iterator
    {
        explicit iterator(const BSTScatterTableBase& arTable) : m_entry(0), m_end(0)
        {
            if (arTable.m_entries) {
                m_entry = arTable.m_entries;
                m_end = arTable.m_entries + arTable.m_capacity;
            }
            while (arTable.m_entries && m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator(Entry* apEntry, Entry* apEnd) : m_entry(apEntry), m_end(apEnd)
        {
            while (m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator& operator++()
        {
            do
                ++m_entry;
            while (m_entry < m_end && !m_entry->next);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return m_entry != arOther.m_entry; }
        Entry* operator->() const { return m_entry; }

        Entry* m_entry;
        Entry* m_end;
    };

    iterator begin() const
    {
        return iterator(*this);
    }
    iterator end() const
    {
        Entry* pend;
        if (m_entries)
            pend = m_entries + m_capacity;
        else
            pend = 0;
        return iterator(pend, pend);
    }

    // src: symbol map (the constructor and destructor as placeholders: the function has no handler)
    void BSTScatterTableBase_ctor(uint32_t auiCount);     // BSTScatterTableBase(uint32_t)
    void BSTScatterTableBase_dtor();                      // ~BSTScatterTableBase()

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

    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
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
};

typedef BSTScatterTableTraits<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SoundTagTraits;

// src: PC_PDB_2019 (the 8 bytes in front of the scatter table)
struct BSTHashMapHeader
{
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, BGSSoundDescriptorForm*, BSTDefaultScatterTable>)
class SoundTagMap : public BSTHashMapHeader, public BSTScatterTable<SoundTagTraits>
{
public:
    typedef BSTScatterTable<SoundTagTraits> Table;

    void swap(SoundTagMap& arOther)
    {
        Table* pthis = this;
        Table* pother = &arOther;
        pthis->Table::swap(*pother);
    }
};

// src: PC_PDB_2019
class BGSSoundTagSet : public TESForm
{
public:
    virtual void InitItemImpl();

    SoundTagMap SoundTags;          // 20
};

// src: PC_PDB_2019 0x1402df060
void BGSSoundTagSet::InitItemImpl()
{
    if (!IsInitialized()) {
        uint32_t uitempID = 0;
        SoundTagMap initMap;
        initMap.BSTScatterTableBase_ctor(SoundTags.size());
        for (SoundTagMap::iterator it = SoundTags.begin(), itEnd = SoundTags.end(); it != itEnd; ++it) {
            BGSSoundDescriptorForm* pdescriptor = it->value;
            uitempID = (uint32_t)(uintptr_t)pdescriptor;
            if (uitempID) {
                AddCompileIndex(uitempID, GetFile(-1));
                pdescriptor = BGSAudio::GetSoundDescriptor(uitempID);
                if (!pdescriptor)
                    continue;
            }
            initMap.SetAt(it->key, pdescriptor);
        }
        SoundTags.swap(initMap);
        SetInitialized(true);
        initMap.BSTScatterTableBase_dtor();
    }
}
}   // namespace f4m_1402df060

// @f4 0x1402df250
// BGSSoundTagSet::ClearData   bgssoundtagset.cpp:126
namespace f4m_1402df260 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_1402df260
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    MapEntry_1402df260* next;       // 0x10
};

// src: reasoned name
struct HashMap_1402df260
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1402df260* buckets;    // 0x20
};

// The object that embeds the table.  src: reasoned name
struct TableOwner_1402df260
{
    uint64_t unk00;                 // 0x00
    uint64_t unk08;                 // 0x08
    uint64_t unk10;                 // 0x10
    uint64_t unk18;                 // 0x18
    uint64_t unk20;                 // 0x20
    HashMap_1402df260 table;        // 0x28
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor(MapEntry_1402df260* entry, uint64_t* value);
void BSFixedString_dtor(MapEntry_1402df260* entry);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

void BGSSoundTagSet_ClearData(TableOwner_1402df260* owner)
{
    MapEntry_1402df260* entry = owner->table.buckets;
    if (entry != 0) {
        uint32_t remaining = owner->table.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(entry);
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
}   // namespace f4m_1402df260

// @f4 0x1402df320
// BGSSoundTagSet::TagMapTESFileHelper::TagMapTESFileHelper   bgssoundtagset.cpp:40
namespace f4m_1402df330 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString_1402df330 {
    void* data;
    uint32_t unk08;
};

struct Source_1402df330 {
    uint8_t unk00[0x14];
    uint32_t unk14;
};

extern "C" BSFixedString_1402df330* BGSSoundTagSet_TagMapTESFileHelper_ctor(BSFixedString_1402df330* self, const BSFixedString_1402df330* other, Source_1402df330* source)
{
    BSFixedString_ctor_2(self, other);
    if (source != nullptr) {
        self->unk08 = source->unk14;
    } else {
        self->unk08 = 0;
    }
    return self;
}
}   // namespace f4m_1402df330

// @f4 0x1402df370
// BGSSoundTagSet::TagMapTESFileHelper::Load   bgssoundtagset.cpp:45
namespace f4m_1402df380 {
// src: reasoned name unknown; kept as the placeholder.

struct ScrapBuffer1402df380
{
    uint8_t* data;
};

struct Source1402df380
{
    uint8_t unk00[0x2b8];
    uint32_t size;
};

struct Target1402df380
{
    void* unk00;
    uint32_t unk08;
};

void MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer1402df380* buffer, uint32_t size, uint32_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer1402df380* buffer);
void TESFile_GetChunkData_2(Source1402df380* source, uint8_t* out, uint32_t size);
void BSFixedString_op_shift_left(Target1402df380* target, const uint8_t* data);

// Serializes the source into a temporary buffer, copies its leading 32-bit
// header into the target and hands the remaining bytes to the target loader.
void BGSSoundTagSet_TagMapTESFileHelper_Load(Target1402df380* target, Source1402df380* source)
{
    uint32_t size = source->size;
    ScrapBuffer1402df380 buffer;
    MemoryManager_AutoScrapBuffer_ctor(&buffer, size, 8);
    uint8_t* data = buffer.data;
    TESFile_GetChunkData_2(source, data, size);
    memcpy_s(&target->unk08, 4, data, 4);
    BSFixedString_op_shift_left(target, data + 4);
    MemoryManager_AutoScrapBuffer_dtor(&buffer);
}
}   // namespace f4m_1402df380

// @f4 0x1402df420
// <lambda_41efea9263faec77df7829de3e375480>::operator()   bgssoundtagset.cpp:111
namespace f4m_1402df430 {
class TESFile;
class BGSSoundDescriptorForm;

class TESForm {
public:
    TESFile* GetFile(int32_t idx);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
};

namespace BGSAudio {
    BGSSoundDescriptorForm* GetSoundDescriptor(uint32_t formID);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& outHash, uint64_t value, uint32_t seed);
}

struct BSFixedString {
    uint64_t data;
};

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct SoundTagTable {
    uint8_t pad00[0x20];
    void* entries;
};

struct BGSSoundTagSet {
    uint8_t pad00[0x08];
    SoundTagTable table;
};

extern bool BSTScatterTableKernel_SetAt(SoundTagTable* table, void* entries, uint32_t hash, const BSFixedString& asTag,
                          BGSSoundDescriptorForm* const& apDescriptor, NoOpPreviousValueFunctor& prev);
extern void BSTScatterTableBase_Rehash(SoundTagTable* table);

static inline uint32_t CalcTagHash(const BSFixedString& asTag) {
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, asTag.data, 0);
    return hash;
}

struct SoundTagResolveFunctor {
    uint32_t* pFormID;
    TESForm* pForm;
    BGSSoundTagSet* pTagSet;

    // src: PC_PDB_2019 0x1402df430
    uint32_t operator()(const BSFixedString& asTag, BGSSoundDescriptorForm* apDescriptor) const;
};

// src: PC_PDB_2019 0x1402df430
uint32_t SoundTagResolveFunctor::operator()(const BSFixedString& asTag, BGSSoundDescriptorForm* apDescriptor) const {
    TESForm* form = pForm;
    uint32_t* formIDPtr = pFormID;
    uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apDescriptor));
    *formIDPtr = formID;
    if (formID != 0 && form != nullptr) {
        TESFile* file = form->GetFile(-1);
        TESForm::AddCompileIndex(*formIDPtr, file);
        apDescriptor = BGSAudio::GetSoundDescriptor(*formIDPtr);
        if (apDescriptor == nullptr) {
            return 1;
        }
    }

    SoundTagTable* table = &pTagSet->table;
    uint32_t hash = CalcTagHash(asTag);
    NoOpPreviousValueFunctor noop;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hash, asTag, apDescriptor, noop)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, asTag, apDescriptor, noop));
    }
    return 1;
}
}   // namespace f4m_1402df430

// @f4 0x1402df510
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1505
namespace f4m_1402df520 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int lambda_41efea92_op_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = lambda_41efea92_op_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_1402df520

// @f4 0x1402df5b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:342
namespace f4m_1402df5c0 {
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

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_1402df5c0

// @f4 0x1402df620
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:962
namespace f4m_1402df630 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1402df630

// @f4 0x1402df6e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:438
namespace f4m_1402df6f0 {
typedef void* PtrT_1402df6f0;
struct FixedStr_1402df6f0 { const void* pData; };
extern "C" void BSFixedString_ctor_2(FixedStr_1402df6f0* dst, const FixedStr_1402df6f0* src);
struct ScatterEntry_1402df6f0;
struct ScatterTable_1402df6f0;

extern "C" {
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1402df6f0* dst, ScatterEntry_1402df6f0* next, const FixedStr_1402df6f0* key, const PtrT_1402df6f0* value);
}
extern ScatterEntry_1402df6f0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1402df6f0* table, ScatterEntry_1402df6f0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_1402df6f0 {
    FixedStr_1402df6f0 key;
    PtrT_1402df6f0 value;
    ScatterEntry_1402df6f0* next;

    __forceinline ScatterEntry_1402df6f0(ScatterEntry_1402df6f0* nextEntry, const FixedStr_1402df6f0& newKey, const PtrT_1402df6f0& newValue) {
        BSFixedString_ctor_2(&key, &newKey); value = newValue; next = nextEntry;
    }
};

struct ScatterTable_1402df6f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402df6f0* sentinel;

    bool SetAt(ScatterEntry_1402df6f0* entries, uint32_t hash, const FixedStr_1402df6f0* key, const PtrT_1402df6f0* value);
};

// src: PC_PDB_2019 0x1402df6f0
bool ScatterTable_1402df6f0::SetAt(ScatterEntry_1402df6f0* entries, uint32_t hash, const FixedStr_1402df6f0* key, const PtrT_1402df6f0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402df6f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402df6f0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402df6f0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1402df6f0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1402df6f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402df6f0), entry, sizeof(ScatterEntry_1402df6f0));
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
}   // namespace f4m_1402df6f0

// @f4 0x1402df850
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1058
namespace f4m_1402df860 {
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
}   // namespace f4m_1402df860

// @f4 0x1402df8f0
// BSTDefaultScatterTable<BSFixedString,BGSSoundDescriptorForm *>::BSTDefaultScatterTable<BSFixedString,BGSSoundDescriptorForm *>   bstscattertable.h:1679
namespace f4m_1402df900 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1402df900

// @f4 0x1402df930
// BSTHashMap<BSFixedString,BGSSoundDescriptorForm *,BSTDefaultScatterTable>::BSTHashMap<BSFixedString,BGSSoundDescriptorForm *,BSTDefaultScatterTable>   bsthashmap.h:455
namespace f4m_1402df940 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1402df940

// @f4 0x1402df970
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BGSSoundDescriptorForm *,BSTDefaultScatterTable<BSFixedString,BGSSoundDescriptorForm *> > >::BSTHashMapBase<BSTHashMapTraits<BSFixedString,BGSSoundDescrip   bsthashmap.h:153
namespace f4m_1402df980 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1402df980

// @f4 0x1402df9b0
// BSTScatterTable<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<BSFixedString,BGSSoundDescripto   bstscattertable.h:1593
namespace f4m_1402df9c0 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1402df9c0

// @f4 0x1402df9f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1012
namespace f4m_1402dfa00 {
extern char DAT_1436e1180;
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
    table->field_10 = &DAT_1436e1180;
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
}   // namespace f4m_1402dfa00

// @f4 0x1402dfaf0
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSSoundDescriptorForm *>::BSTScatterTableDefaultKVStorage<BSFixedString,BGSSoundDescriptorForm *>   bstscattertable.h:1611
namespace f4m_1402dfb00 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1402dfb00

// @f4 0x1402dfb20
// BSTScatterTableEntry<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1402dfb30 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1402dfb30

// @f4 0x1402dfbe0
// ConcreteFormFactory<BGSSoundTagSet,153>::ConcreteFormFactory<BGSSoundTagSet,153>   tesform.h:206
namespace f4m_1402dfbf0 {
class TESForm;
class BGSSoundTagSet;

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
ConcreteFormFactory<BGSSoundTagSet, 153>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(153, this);
}
}   // namespace f4m_1402dfbf0

// @f4 0x1402dfc60
// BGSSoundTagSet::TagMapTESFileHelper::TagMapTESFileHelper   bgssoundtagset.h:77
namespace f4m_1402dfc70 {
extern "C" {
    void BSFixedString_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint64_t unk_field_4;
};

void* BGSSoundTagSet_TagMapTESFileHelper_ctor_2(void* self) {
    BSFixedString_ctor(self);
    ((TargetObject*)self)->unk_field_2 = 0;
    return self;
}
}   // namespace f4m_1402dfc70

// @f4 0x1402dfcc0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1024
namespace f4m_1402dfcd0 {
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
}   // namespace f4m_1402dfcd0

// @f4 0x1402dfdd0
// ConcreteFormFactory<BGSSoundTagSet,153>::~ConcreteFormFactory<BGSSoundTagSet,153>   tesform.h:207
namespace f4m_1402dfde0 {
class TESForm;
class BGSSoundTagSet;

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
ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(153);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402dfde0

// @f4 0x1402dfe90
// BSTScatterTableEntry<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402dfea0 {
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
}   // namespace f4m_1402dfea0

// @f4 0x1402dfef0
// ConcreteFormFactory<BGSSoundTagSet,153>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402dff00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundTagSet;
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

ConcreteFormFactory<BGSSoundTagSet, 153>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSSoundTagSet, 153>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402dff00
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dff60
// ConcreteObjectFormFactory<BGSSoundTagSet,153,122,8>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402dff70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundTagSet;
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

ConcreteFormFactory<BGSSoundTagSet, 153>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSSoundTagSet, 153>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundTagSet, 153>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402dff70
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dffd0
// BGSSoundTagSet::`scalar deleting destructor'
namespace f4m_1402dffe0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c6dd18[];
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

void* BGSSoundTagSet_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142c6dd18;
    BSTScatterTableBase_dtor(reinterpret_cast<uint8_t*>(self) + 40);
    TESForm_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1402dffe0

// @f4 0x1402e0040
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1402e0050 {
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

// BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*>: one slot of the hash table.
struct BSFixedStringBGSSoundDescriptorFormEntry {
    void* key;
    void* value;
    BSFixedStringBGSSoundDescriptorFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*>>
struct BSFixedStringBGSSoundDescriptorFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBGSSoundDescriptorFormEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSFixedStringBGSSoundDescriptorFormEntry), 0, false);
}
}   // namespace f4m_1402e0050

// @f4 0x1402e0100
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:209
namespace f4m_1402e0110 {
struct FixedString
{
    const char* entry;
};

struct Callback;
struct EventSource;
struct EventBinding
{
    FixedString name;
    Callback* callback;
    EventSource* source;
};

FixedString* BSFixedString_ctor_2(FixedString* destination, const FixedString& source);

void BSTScatterTableKernel_ConstructEntry(EventBinding* binding, EventSource* source,
                   const FixedString& name, Callback* const& callback)
{
    if (binding)
    {
        BSFixedString_ctor_2(&binding->name, name);
        binding->callback = callback;
        binding->source = source;
    }
}
}   // namespace f4m_1402e0110

// @f4 0x1402e0150
// ConcreteFormFactory<BGSSoundTagSet,153>::Create   tesform.h:210
namespace f4m_1402e0160 {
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

class BSFixedString;
class BGSSoundDescriptorForm;
extern char DAT_1436e1180;

template<class Key, class Value>
class BSTHashMap {
    struct Entry;
    unsigned char policyData[12];
    unsigned capacity, free, good;
    const void* sentinel;
    struct Allocator {
        void* policy;
        Entry* entries;
        Allocator() : entries(0) {}
    } allocator;
public:
    BSTHashMap() : capacity(0), free(0), good(0), sentinel(&DAT_1436e1180) {}
};

class BGSSoundTagSet : public TESForm {
    BSTHashMap<BSFixedString, BGSSoundDescriptorForm*> soundTags;
public:
    BGSSoundTagSet() { formType = 153; }
    virtual ~BGSSoundTagSet();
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
// src: PC_PDB_2019 0x1402e0160
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSSoundTagSet, 153>::Create();
}   // namespace f4m_1402e0160

// @f4 0x1402e01d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402e01e0 {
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
}   // namespace f4m_1402e01e0

// @f4 0x1402e0260
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:301
namespace f4m_1402e0270 {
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

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1402e0270

// @f4 0x1402e02c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1133
namespace f4m_1402e02d0 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1402e02d0

// @f4 0x1402e0360
// ConcreteFormFactory<BGSSoundTagSet,153>::GetFormID   tesform.h:219
namespace f4m_1402e0370 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundTagSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundTagSetFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x99);
}
}   // namespace f4m_1402e0370

// @f4 0x1402e0370
// ConcreteFormFactory<BGSSoundTagSet,153>::GetFormName   tesform.h:215
namespace f4m_1402e0380 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e0380

// @f4 0x1402e0380
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:236
namespace f4m_1402e0390 {
// BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*>: one slot of the hash table.
struct BSFixedStringBGSSoundDescriptorFormEntry {
    void* key;
    void* value;
    BSFixedStringBGSSoundDescriptorFormEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BGSSoundDescriptorForm*: the counts of a hash table.
struct BSFixedStringBGSSoundDescriptorFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBGSSoundDescriptorFormEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringBGSSoundDescriptorFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBGSSoundDescriptorFormEntry* BSFixedStringBGSSoundDescriptorFormEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringBGSSoundDescriptorFormEntry* entries)
{
    BSFixedStringBGSSoundDescriptorFormEntry* entry = nullptr;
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
}   // namespace f4m_1402e0390

// @f4 0x1402e03e0
// ConcreteObjectFormFactory<BGSSoundTagSet,153,122,8>::GetObjectCategory   tesform.h:235
namespace f4m_1402e03f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundTagSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundTagSetFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1402e03f0

// @f4 0x1402e03f0
// ConcreteObjectFormFactory<BGSSoundTagSet,153,122,8>::GetObjectName   tesform.h:233
namespace f4m_1402e0400 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e0400

// @f4 0x1402e0400
// ConcreteObjectFormFactory<BGSSoundTagSet,153,122,8>::GetObjectType   tesform.h:234
namespace f4m_1402e0410 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSSoundTagSet factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(122);
}
}   // namespace f4m_1402e0410

// @f4 0x1402e0410
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:171
namespace f4m_1402e0420 {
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
}   // namespace f4m_1402e0420

// @f4 0x1402e0430
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:217
namespace f4m_1402e0440 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1402e0440

// @f4 0x1402e0450
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:215
namespace f4m_1402e0460 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1402e0460

// @f4 0x1402e0470
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:213
namespace f4m_1402e0480 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1402e0480

// @f4 0x1402e0480
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:701
namespace f4m_1402e0490 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_1402e0490

// @f4 0x1402e04a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:148
namespace f4m_1402e04b0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402e04b0

// @f4 0x1402e04b0
// BGSSoundTagSet::TagMapTESFileHelper::QDescriptorAsForm   bgssoundtagset.h:79
namespace f4m_1402e04c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402e04c0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BGSSoundTagSet_TagMapTESFileHelper_QDescriptorAsForm(Owner_1402e04c0* p) { return p->value; }
}   // namespace f4m_1402e04c0

// @f4 0x1402e04c0
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSSoundDescriptorForm *>::QKey   bstscattertable.h:1615
namespace f4m_1402e04d0 {
// Returns the pointer it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1402e04d0

// @f4 0x1402e04d0
// BSTScatterTableEntry<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1402e04e0 {
// Returns the pointer it is given, unchanged.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1402e04e0

// @f4 0x1402e04e0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BGSSoundDescriptorForm *,BSTDefaultScatterTable<BSFixedString,BGSSoundDescriptorForm *> > >::QSize   bsthashmap.h:309
namespace f4m_1402e04f0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1402e04f0

// @f4 0x1402e04f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1243
namespace f4m_1402e0500 {
struct Record_1402e0500
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_1402e0500* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1402e0500

// @f4 0x1402e0500
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:163
namespace f4m_1402e0510 {
// src: reasoned name

extern unsigned char DAT_1436e1180[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e1180;
}
}   // namespace f4m_1402e0510

// @f4 0x1402e0510
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSSoundDescriptorForm *>::QValue   bstscattertable.h:1616
namespace f4m_1402e0520 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402e0520

// @f4 0x1402e0520
// BSTScatterTableEntry<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402e0530 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402e0530

// @f4 0x1402e0530
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:916
namespace f4m_1402e0540 {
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
struct FormPairRehashMapTag;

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
typedef BSTScatterTable<uint64_t, uint64_t, FormPairRehashMapTag> FormPairScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    FormPairScatterTable* table,
    FormPairScatterTable::Entry* entries,
    uint32_t hash,
    FormPairScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, FormPairRehashMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, FormPairRehashMapTag>::Grow() {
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
}   // namespace f4m_1402e0540

// @f4 0x1402e0680
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:370
namespace f4m_1402e0690 {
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
}   // namespace f4m_1402e0690

// @f4 0x1402e07d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1077
namespace f4m_1402e07e0 {
struct HashMap_1402e07e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402e07e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402e07e0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1402e07e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402e07e0

// @f4 0x1429c0df0
// `anonymous namespace'::`dynamic initializer for 'sSoundTagSetFactory''   bgssoundtagset.cpp:20
namespace f4m_1429c0e00 {
extern void* sSoundTagSetFactory_f;
extern void* DAT_142c6dfc8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sSoundTagSetFactory();
int atexit_f(void (*apFunc)());

void init_sSoundTagSetFactory()
{
	IFormFactory_RegisterFormFactory(0x99, &sSoundTagSetFactory_f);
	sSoundTagSetFactory_f = DAT_142c6dfc8;
	atexit_f(destroy_sSoundTagSetFactory);
}
}   // namespace f4m_1429c0e00
