#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "Setting.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x1402dad60
// BGSSoundKeywordMapping::BGSSoundKeywordMapping   bgssoundkeywordmapping.cpp:31
namespace f4m_1402dad70 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the two maps (0xDEADBEEF).  src: reasoned
extern uint32_t DAT_1436e1088;
extern uint32_t DAT_1436e108c;
// src: PC_PDB_2019 (data name)
extern SettingT<INISettingCollection> fDefaultVATSDescriptorThreshold;

class BGSSoundDescriptorForm;
// Which sound descriptor plays for a keyword.  src: PC_PDB_2019 (class name, field names)
class BGSSoundKeywordMapping : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSoundKeywordMapping();
    virtual ~BGSSoundKeywordMapping();
    // A BSTSet<BGSKeyword*> (the same layout as a map).  src: PC_PDB_2019 (field name)
    BSTHashMap<&DAT_1436e1088> KeywordSet;
    BSTHashMap<&DAT_1436e108c> ReverbDescMap;
    BGSSoundDescriptorForm* pDescriptor;
    BGSSoundDescriptorForm* pExteriorTail;
    BGSSoundDescriptorForm* pVATSDescriptor;
    float fVATSDescThreshold;
};

BGSSoundKeywordMapping::BGSSoundKeywordMapping() : pDescriptor(0), pExteriorTail(0), pVATSDescriptor(0)
{
    fVATSDescThreshold = fDefaultVATSDescriptorThreshold.uValue.f;
    formType = 0x94;
}
}   // namespace f4m_1402dad70

// @f4 0x1402dae20
// BGSSoundKeywordMapping::GetReverbDescriptor   bgssoundkeywordmapping.cpp:219
namespace f4m_1402dae30 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_1402dae30 { uint32_t key; void* value; Entry_1402dae30* next; };

struct Table_1402dae30 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1402dae30* sentinel;
    uint8_t pad18[0x8];
    Entry_1402dae30* entries;

    __forceinline Entry_1402dae30* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1402dae30* result = 0;
        if (entries) {
            Entry_1402dae30* e = &entries[hash & (capacity - 1)];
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

struct Owner_1402dae30 {
    uint8_t pad0[0x58];
    Table_1402dae30 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1402dae30(Owner_1402dae30* table, uint32_t key)
{
    void* value = 0;
    Entry_1402dae30* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1402dae30

// @f4 0x1402db170
// BGSSoundKeywordMapping::ClearData   bgssoundkeywordmapping.cpp:51
namespace f4m_1402db180 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

class BGSKeyword;
class BGSSoundDescriptorForm;

struct SoundKeywordEntry {
    BGSKeyword* key;
    SoundKeywordEntry* next;
};

struct SoundReverbEntry {
    unsigned int key;
    BGSSoundDescriptorForm* value;
    SoundReverbEntry* next;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor(BGSKeyword* const& key, BGSKeyword* const& value);
extern "C" void BSTScatterTableKernel_NoOpFunctor_2(const unsigned int& key, BGSSoundDescriptorForm* const& value);

struct SoundKeywordTable {
    uint32_t allocatorState;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;

    void ResetFreeEntries()
    {
        freeCount = 0;
        lastFree = 0;
    }
    const SoundKeywordEntry* terminator;
    uint64_t allocator;
    SoundKeywordEntry* entries;
};

struct SoundReverbTable {
    uint32_t allocatorState;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    const SoundReverbEntry* terminator;
    uint64_t allocator;
    SoundReverbEntry* entries;
};

class BGSSoundKeywordMapping {
    unsigned char formData[0x20];
    SoundKeywordTable soundKeywords;
    unsigned char keywordTablePadding[8];
    SoundReverbTable reverbs;

public:
    virtual void ClearData();
};

// src: PC_PDB_2019 0x1402db180
void BGSSoundKeywordMapping::ClearData()
{
    if (soundKeywords.entries) {
        SoundKeywordEntry* entry = soundKeywords.entries;
        for (uint32_t remaining = soundKeywords.size; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor(entry->key, entry->key);
                entry->next = nullptr;
            }
        }
        SoundKeywordEntry* storage = soundKeywords.entries;
        MemoryManager::GetSingleton()->Deallocate(storage, false);
        soundKeywords.size = 0;
        soundKeywords.entries = nullptr;
    } else {
        soundKeywords.size = 0;
    }
    soundKeywords.ResetFreeEntries();

    if (reverbs.entries) {
        SoundReverbEntry* entry = reverbs.entries;
        for (uint32_t remaining = reverbs.size; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_2(entry->key, entry->value);
                entry->next = nullptr;
            }
        }
        SoundReverbEntry* storage = reverbs.entries;
        MemoryManager::GetSingleton()->Deallocate(storage, false);
        reverbs.entries = nullptr;
        reverbs.size = 0;
    } else {
        reverbs.size = 0;
    }
    reverbs.lastFree = reverbs.freeCount = reverbs.size;
}
}   // namespace f4m_1402db180

// @f4 0x1402db2a0
// BGSSoundKeywordMapping::Load   bgssoundkeywordmapping.cpp:72
namespace f4m_1402db2b0 {
// src: RTTI (BGSSoundKeywordMapping, vtable slot 9). Loads a sound keyword
// mapping record from the plugin file: reads every chunk, adding keywords to
// a set and reverb-class sounds to a map.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);
void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

static inline uint32_t HashFormKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

static inline uint32_t HashReverbKey(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

struct KeywordSetEntry
{
    uint64_t key;
    KeywordSetEntry* next;
};

struct KeywordSet
{
    void BSTScatterTableBase_Rehash();

    KeywordSetEntry* GetFreeEntry()
    {
        KeywordSetEntry* result = 0;
        if (freeCount) {
            do {
                freeIndex = (freeIndex - 1) & (capacity - 1);
                KeywordSetEntry* entry = &entries[freeIndex];
                if (!entry->next)
                    result = entry;
            } while (!result);
            --freeCount;
        }
        return result;
    }

    void Insert(uint64_t key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        for (;;) {
            KeywordSetEntry* table = entries;
            if (table) {
                KeywordSetEntry* bucket = &table[size_t(hash) & (capacity - 1)];
                if (!bucket->next) {
                    bucket->key = key;
                    bucket->next = sentinel;
                    --freeCount;
                    return;
                }
                KeywordSetEntry* entry = bucket;
                do {
                    if (entry->key == key)
                        return;
                    entry = entry->next;
                } while (entry != sentinel);
                KeywordSetEntry* freeEntry = GetFreeEntry();
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    KeywordSetEntry* home = &table[size_t(residentHash) & (capacity - 1)];
                    if (bucket == home) {
                        freeEntry->key = key;
                        freeEntry->next = bucket->next;
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket)
                            home = home->next;
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        bucket->next = sentinel;
                        bucket->key = key;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash();
        }
    }

    uint32_t unk00;
    uint32_t capacity;           // +0x04
    uint32_t freeCount;          // +0x08
    uint32_t freeIndex;          // +0x0c
    KeywordSetEntry* sentinel;   // +0x10
    uint64_t unk18;
    KeywordSetEntry* entries;    // +0x20
};

struct ReverbEntry
{
    uint32_t key;
    uint32_t value;
};

struct ReverbMap
{
    bool BSTScatterTableKernel_SetAt(void* table, uint32_t hash, const uint32_t* key, const uint64_t* value, bool* inserted);
    void BSTScatterTableBase_Rehash_2();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void*    sentinel;
    uint64_t unk18;
    void*    entries;            // +0x20
};

class SoundFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    void TESForm_LoadVMData(TESFile* file);
    void TESForm_LoadSoundTagComponent(TESFile* file);
    void TESForm_LoadForm(TESFile* file);
    void TESForm_SetInitialized(uint32_t value);

    uint64_t unk08[4];
};

class BGSSoundKeywordMapping : public SoundFormPart
{
public:
    bool BGSSoundKeywordMapping_Load(TESFile* file);

    KeywordSet keywords;         // +0x28
    uint64_t unk50;
    ReverbMap reverbSounds;      // +0x58
    uint64_t sound;              // +0x80
    uint64_t exteriorSound;      // +0x88
    uint64_t indoorSound;        // +0x90
    uint32_t chance;             // +0x98
};

int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void    MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESFile_GetChunkDataStructStream(TESFile* file, ReverbEntry* entry);

bool BGSSoundKeywordMapping::BGSSoundKeywordMapping_Load(TESFile* file)
{
    uint32_t value = 0;
    TESForm_LoadForm(file);
    TESForm_SetInitialized(0);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        switch (chunk) {
        case 'MANK':
            {
                value = 0;
                TESFile_GetChunkData(file, &value, 4);
                uint64_t key = value;
                KeywordSet* set = &keywords;
                uint32_t hash = HashFormKey(key);
                for (;;) {
                    KeywordSetEntry* table = set->entries;
                    if (table) {
                        KeywordSetEntry* bucket = &table[size_t(hash) & (set->capacity - 1)];
                        if (!bucket->next) {
                            KeywordSetEntry* end = set->sentinel;
                            bucket->key = key;
                            bucket->next = end;
                            --set->freeCount;
                            goto inserted;
                        }
                        KeywordSetEntry* entry = bucket;
                        do {
                            if (entry->key == key)
                                goto inserted;
                            entry = entry->next;
                        } while (entry != set->sentinel);
                        KeywordSetEntry* freeEntry = set->GetFreeEntry();
                        if (freeEntry) {
                            KeywordSetEntry* home = &table[size_t(HashFormKey(bucket->key)) & (set->capacity - 1)];
                            if (bucket == home) {
                                KeywordSetEntry* next = bucket->next;
                                freeEntry->key = key;
                                freeEntry->next = next;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                                home->next = freeEntry;
                                bucket->next = set->sentinel;
                                bucket->key = key;
                            }
                            goto inserted;
                        }
                    }
                    set->BSTScatterTableBase_Rehash();
                }
            inserted:;
            }
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    Template_Items_Load(objectTemplate, file);
            }
            break;
        case 'DAMV':
            TESForm_LoadVMData(file);
            break;
        case 'DIDE':
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData(file, text, file->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 'DNBO':
            LoadBounds(file);
            break;
        case 'MAND':
            {
                value = 0;
                TESFile_GetChunkData(file, &value, 4);
                sound = value;
            }
            break;
        case 'MANE':
            {
                value = 0;
                TESFile_GetChunkData(file, &value, 4);
                exteriorSound = value;
            }
            break;
        case 'MANV':
            {
                value = 0;
                TESFile_GetChunkData(file, &value, 4);
                indoorSound = value;
            }
            break;
        case 'MANT':
            TESFile_GetChunkData(file, &chance, 4);
            break;
        case 'MANR':
            {
                ReverbEntry entry = { 0, 0 };
                TESFile_GetChunkDataStructStream(file, &entry);
                uint64_t reverb = entry.value;
                uint32_t hash = HashReverbKey(entry.key);
                bool inserted;
                while (!reverbSounds.BSTScatterTableKernel_SetAt(reverbSounds.entries, hash, &entry.key, &reverb, &inserted))
                    reverbSounds.BSTScatterTableBase_Rehash_2();
            }
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'PCTS':
            TESForm_LoadSoundTagComponent(file);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace f4m_1402db2b0

// @f4 0x1402dbbe0
// <lambda_40111c93bffb21d6e70561abb5200992>::operator()   bgssoundkeywordmapping.cpp:161
namespace f4m_1402dbbf0 {
struct TESForm;
struct TESFile;
struct NoOpPreviousValueFunctor_1402dbbf0 {};

extern "C" void* DAT_1436cb140;
extern "C" void* DAT_1436cdf48;
extern "C" TESFile* TESForm_GetFile(TESForm* form, int32_t fileIndex);
extern "C" void TESForm_AddCompileIndex(uint32_t* formID, TESFile* file);
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t formID);
extern "C" void* RTDynamicCast(void* object, int32_t baseOffset, void* sourceType, void* targetType, int32_t isReference);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* out, TESForm* form, int32_t flags);
extern "C" bool BSTScatterTableKernel_SetAt_2(void* self, void* list, uint32_t formID, TESForm** first, TESForm** second, struct NoOpPreviousValueFunctor_1402dbbf0* scratch);
extern "C" void BSTScatterTableBase_Rehash(void* self);

struct Iterable_1402dbbf0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Wrapper_1402dbbf0
{
    void* unk00;
    Iterable_1402dbbf0 item;
};

struct Owner_1402dbbf0
{
    TESForm* form;
    Wrapper_1402dbbf0* wrapper;
};

int lambda_40111c93_op_call(Owner_1402dbbf0* owner, TESForm* keyword)
{
    TESForm* ownerForm = owner->form;
    uint32_t formID = (uint32_t)(uint64_t)keyword;

    if (formID != 0 && ownerForm != 0)
    {
        TESFile* file = TESForm_GetFile(ownerForm, -1);
        TESForm_AddCompileIndex(&formID, file);
        keyword = (TESForm*)RTDynamicCast(TESForm_GetFormByNumericID(formID), 0, &DAT_1436cb140, &DAT_1436cdf48, 0);
        if (keyword == 0)
            return 1;
    }

    Iterable_1402dbbf0* item = &owner->wrapper->item;
    uint32_t resolved;
    BSCRC32_GenerateCRC_2(&resolved, keyword, 0);
    uint32_t id = resolved;

    NoOpPreviousValueFunctor_1402dbbf0 scratch;
    while (!BSTScatterTableKernel_SetAt_2(item, item->unk20, id, &keyword, &keyword, &scratch))
        BSTScatterTableBase_Rehash(item);

    return 1;
}
}   // namespace f4m_1402dbbf0

// @f4 0x1402dbd10
// <lambda_5c8ec54bcd7650d1ba4a8b5d79efb4ca>::operator()   bgssoundkeywordmapping.cpp:173
namespace f4m_1402dbd20 {
class TESFile;
class BGSSoundDescriptorForm;
class TESForm
{
public:
    TESFile* GetFile(int);
    static void AddCompileIndex(unsigned int&, TESFile*);
};

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

template <class K, class V> struct BSTScatterTableDefaultKVStorage;
template <class K, class V, template <class, class> class S> struct BSTScatterTableEntry;
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef K key_type;
    typedef V value_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    struct NoOpPreviousValueFunctor {};
    template <class F>
    bool SetAt(typename Traits::entry_type*, unsigned int, const typename Traits::key_type&,
               const typename Traits::value_type&, F&);

    unsigned int uiSize;                       // guess
    unsigned int uiFree;                       // guess
    unsigned int uiLastFree;                   // guess
    typename Traits::entry_type* pTerminator;  // guess
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    void Rehash();
    typename Traits::allocator_type allocator;
    typename Traits::entry_type* pTable;

public:
    // Name is a guess; the symbols have no out-of-line copy.
    void InsertHashedKey(unsigned int hashKey, const typename Traits::key_type& key, const typename Traits::value_type& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, hashKey, 0);
        const unsigned int hash = crc;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        while (!this->SetAt(pTable, hash, key, value, previous))
            Rehash();
    }
};

typedef BSTScatterTableEntry<unsigned int, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage> SoundEntry;
typedef BSTScatterTableTraits<unsigned int, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<SoundEntry>, 8> SoundTraits;

// The real map type is not in the symbols: the table argument is a stand-in.
template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

typedef BSTHashMapBase<BSTHashMapTraits<unsigned int, BGSSoundDescriptorForm*,
    BSTScatterTableBase<SoundTraits> > > SoundMap;

// The capture member names are inferred.
struct SoundMapCapture
{
    unsigned int& formID;
    TESForm* form;
    SoundMap& map;
};

// src: PC_PDB_2019 0x1402dbd20
int lambda_5c8ec54b_op_call(const SoundMapCapture& capture, unsigned int auiKey, BGSSoundDescriptorForm* apDescriptor)
{
    const unsigned int key = auiKey;
    const unsigned int rawID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apDescriptor));
    TESForm* form = capture.form;
    unsigned int& id = capture.formID;
    id = rawID;
    if (rawID && form)
    {
        TESForm::AddCompileIndex(id, form->GetFile(-1));
        apDescriptor = BGSAudio::GetSoundDescriptor(id);
        if (!apDescriptor)
            return 1;
    }
    capture.map.InsertHashedKey(key, auiKey, apDescriptor);
    return 1;
}
}   // namespace f4m_1402dbd20

// @f4 0x1402dc5d0
// TESFile::GetChunkDataStructStream<BGSSoundKeywordMapping::ReverbMapTESFileHelper>   tesfile.h:638
namespace f4m_1402dc5e0 {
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
    bool GetChunkDataStructStream(T& aStruct);

    char pad00[0x2b0];
    uint16_t id;            // 0x2b0
    uint16_t pad2b2[3];
    uint32_t chunkSize;     // 0x2b8
};

// src: PC_PDB_2019 0x1402dc5e0
template <class T>
bool TESFile::GetChunkDataStructStream(T& aStruct)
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

template bool TESFile::GetChunkDataStructStream<BGSSoundKeywordMapping::ReverbMapTESFileHelper>(BGSSoundKeywordMapping::ReverbMapTESFileHelper&);
}   // namespace f4m_1402dc5e0

// @f4 0x1429c0dc0
// `anonymous namespace'::`dynamic initializer for 'sSoundKeywordMappingFactory''   bgssoundkeywordmapping.cpp:24
namespace f4m_1429c0dd0 {
extern void* sSoundKeywordMappingFactory_f;
extern void* DAT_142c6dcb8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sSoundKeywordMappingFactory();
int atexit_f(void (*apFunc)());

void init_sSoundKeywordMappingFactory()
{
	IFormFactory_RegisterFormFactory(0x94, &sSoundKeywordMappingFactory_f);
	sSoundKeywordMappingFactory_f = DAT_142c6dcb8;
	atexit_f(destroy_sSoundKeywordMappingFactory);
}
}   // namespace f4m_1429c0dd0
