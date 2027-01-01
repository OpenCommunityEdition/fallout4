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

// @f4 0x1402dade0
// BGSSoundKeywordMapping::~BGSSoundKeywordMapping   bgssoundkeywordmapping.cpp:37
namespace f4m_1402dadf0 {
struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* DAT_142c6d9e8[];
void BSTScatterTableBase_dtor(void* apThis);
void BSTScatterTableBase_dtor_2(void* apThis);
void TESForm_dtor(Object* apThis);

void BGSSoundKeywordMapping_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c6d9e8;
	BSTScatterTableBase_dtor(&apThis->k58);
	BSTScatterTableBase_dtor_2(&apThis->k28);
	TESForm_dtor(apThis);
}
}   // namespace f4m_1402dadf0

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

// @f4 0x1402db140
// BGSSoundKeywordMapping::InitializeData   bgssoundkeywordmapping.cpp:42
namespace f4m_1402db150 {
extern float DAT_1436e1068;

float BGSSoundKeywordMapping_InitializeData(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = static_cast<uint64_t>(0);
    const float value4 = DAT_1436e1068;
    *reinterpret_cast<float*>(arg1 + 0x98) = value4;
    return value4;
}
}   // namespace f4m_1402db150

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

// @f4 0x1402dbe00
// <lambda_e2569c661c8610c6831c9d0e7c9003c8>::operator()   bgssoundkeywordmapping.cpp:195
namespace f4m_1402dbe10 {
struct Object;
struct Type1_0;
struct Elem2_8;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem2_8
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned int BGSAudio_GetSoundKeywordPriority(unsigned __int64);

unsigned int lambda_e2569c66_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int r0 = BGSAudio_GetSoundKeywordPriority(auiArg1);
	Type1_0* v0 = (Type1_0*)apThis->p0;
	unsigned int v1 = v0->k0.capacity;
	unsigned int v2 = (unsigned int)r0;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->p0->k0);
	unsigned int r1 = v0->k18.AddUninitialized(kLocalm18, v1, 0x10);
	if ((unsigned int)r1 != 0xffffffff)
	{
	Elem2_8* v3 = (Elem2_8*)&((Elem2_8*)v0->k0.data)[(unsigned __int64)((unsigned int)r1)];
	if (v3)
	{
	v3->u0 = v2;
	v3->u8 = auiArg1;
	}
	}
	return 1;
}
}   // namespace f4m_1402dbe10

// @f4 0x1402dbec0
// <lambda_40f4a315c6460911a3db7049655cff5a>::operator()   bgssoundkeywordmapping.cpp:209
namespace f4m_1402dbed0 {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_1402dbed0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Source_1402dbed0
{
    char pad00[8];
    void* value;                // 0x08
};

struct Holder_1402dbed0
{
    ScrapArray_1402dbed0* array;

    int lambda_40f4a315_op_call(Source_1402dbed0* source);
};

int Holder_1402dbed0::lambda_40f4a315_op_call(Source_1402dbed0* source)
{
    ScrapArray_1402dbed0* a = array;
    uint32_t capacity = a->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(a);
    uint32_t index = a->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
        new (a->data + index) void*(source->value);
    return 1;
}
}   // namespace f4m_1402dbed0

// @f4 0x1402dbf30
// BSTArray<BSTTuple<unsigned int,BGSKeyword const *>,BSScrapArrayAllocator>::Add<unsigned int,BGSKeyword const *>   bstarray.inl:641
namespace f4m_1402dbf40 {
class BGSKeyword;

struct Element_1402dbf40
{
    Element_1402dbf40(uint32_t aKey, const BGSKeyword* aKeyword) : key(aKey), keyword(aKeyword) {}

    uint32_t key;                   // 0x00
    const BGSKeyword* keyword;      // 0x08
};

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                     // 0x00
    Element_1402dbf40* data;        // 0x08
    uint32_t capacity;              // 0x10
};

class ScrapArray_1402dbf40 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;              // 0x18
};

uint32_t BSTArray_Add(ScrapArray_1402dbf40* array, uint32_t aP0, const BGSKeyword* aP1)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Element_1402dbf40));
    if (index != 0xffffffff)
        new (array->data + index) Element_1402dbf40(aP0, aP1);
    return index;
}
}   // namespace f4m_1402dbf40

// @f4 0x1402dbfa0
// ArrayPartitionRecursive<BSTTuple<unsigned int,BGSKeyword const *>,<lambda_838ded0595e78ed97ecac11006c7d2d0>,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_1402dbfb0 {
// addr: 0x140830ab0
// src: public PC_PDB_2019 0x140830ab0 symbol name
// ArrayPartitionRecursive<BSTTuple<unsigned int,BGSKeyword const *>,<lambda>,BSScrapArrayAllocator>
// The sort functor is inlined: it compares the tuple keys as a signed difference.

namespace BSTArrayInternal
{
    void SwapElements(void* apA, void* apB, void* apTemp, unsigned int auiSize);
}

class BGSKeyword;

struct KeywordTuple_140830ab0
{
    unsigned int first;
    const BGSKeyword* second;
};

struct KeywordTupleArray_140830ab0
{
    void* pAllocator;
    KeywordTuple_140830ab0* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

struct KeywordTupleCompare_140830ab0
{
};

unsigned int ArrayPartitionRecursive_f(KeywordTupleArray_140830ab0& arArray, KeywordTupleCompare_140830ab0& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char temp[16];
    unsigned int low = aiLowIndex;
    const KeywordTuple_140830ab0& pivot = arArray.pData[aiLowIndex];
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && (int)(pivot.first - arArray.pData[high].first) > 0) {
            --high;
        }
        while (low < high && (int)(pivot.first - arArray.pData[low].first) <= 0) {
            ++low;
        }
        if (low < high) {
            BSTArrayInternal::SwapElements(&arArray.pData[low], &arArray.pData[high], temp, sizeof(KeywordTuple_140830ab0));
        }
    }
    BSTArrayInternal::SwapElements(&arArray.pData[aiLowIndex], &arArray.pData[high], temp, sizeof(KeywordTuple_140830ab0));
    return high;
}
}   // namespace f4m_1402dbfb0

// @f4 0x1402dc090
// ArrayQuickSortRecursive<BSTTuple<unsigned int,BGSKeyword const *>,<lambda_838ded0595e78ed97ecac11006c7d2d0>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_1402dc0a0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_f(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1402dc0a0

// @f4 0x1402dc170
// BSTSetBase<BSTSetTraits<BGSKeyword *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_40111c93bffb21d6e70561abb5200992> >   bstset.h:102
namespace f4m_1402dc180 {
extern "C" uint32_t lambda_40111c93_op_call(void* visitor, uint64_t key);

struct _1402dc180_Entry {
    uint64_t key;
    _1402dc180_Entry* next;
};

struct _1402dc180_Iter {
    _1402dc180_Entry* cur;
    _1402dc180_Entry* end;

    _1402dc180_Iter(_1402dc180_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1402dc180_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1402dc180_Entry* entries;

    _1402dc180_Iter Begin() const {
        return _1402dc180_Iter(entries, cap);
    }

    _1402dc180_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _1402dc180_TraverseEntries(_1402dc180_Table* table, void* visitor) {
    _1402dc180_Iter it = table->Begin();
    _1402dc180_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_40111c93_op_call(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1402dc180

// @f4 0x1402dc210
// BSTArray<BSTTuple<unsigned int,BGSKeyword const *>,BSScrapArrayAllocator>::ForEach<<lambda_40f4a315c6460911a3db7049655cff5a> >   bstarray.h:700
namespace f4m_1402dc220 {
extern uint8_t DAT_142c496c8;

struct Entry {
    uint64_t a;
    uint64_t b;
};

class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

class EntryArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Entry* begin() const { return empty() ? 0 : static_cast<Entry*>(data); }
    Entry* end() const { return empty() ? 0 : static_cast<Entry*>(data) + size; }
};

int BSTArray_ForEach(EntryArray* arr, ScrapArray** holder)
{
    for (const Entry& entry : *arr) {
        ScrapArray* dst = *holder;
        uint32_t cap = dst->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(dst);
        uint32_t index = dst->AddUninitialized(functor, cap, 8);
        *(void**)&functor = &DAT_142c496c8;
        if (index != 0xffffffff) {
            uint64_t* slot = (uint64_t*)dst->data + index;
            if (slot) {
                *slot = entry.b;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402dc220

// @f4 0x1402dc2e0
// BSTSetBase<BSTSetTraits<BGSKeyword *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_e2569c661c8610c6831c9d0e7c9003c8> >   bstset.h:102
namespace f4m_1402dc2f0 {
void BSTScatterTableBase_ForEachImpl(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1402dc2f0

// @f4 0x1402dc300
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1505
namespace f4m_1402dc310 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int lambda_5c8ec54b_op_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_2(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = lambda_5c8ec54b_op_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_1402dc310

// @f4 0x1402dc3a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *,B   bstscattertable.h:1505
namespace f4m_1402dc3b0 {
struct Visitor;
uint32_t lambda_40111c93_op_call(Visitor* visitor, void* item);

// One slot of the set: the item and the chain link, which is null while the slot is free.
struct SetEntry {
    void* item;
    SetEntry* next;
};

// Walks the used slots of a set.
struct SetIterator {
    SetIterator() : entry(0), end(0) {}

    void SkipFree()
    {
        while (IsFree()) {
            ++entry;
        }
    }

    // Whether the iterator stands on a slot that holds nothing.
    bool IsFree() const { return entry < end && !entry->next; }

    SetIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < end && !entry->next);
        return *this;
    }

    SetEntry* entry;
    SetEntry* end;
};

// Passes each item on to a visitor.
struct VisitItem {
    uint32_t operator()(void* item) const { return lambda_40111c93_op_call(visitor, item); }

    Visitor* visitor;
};

// Scatter table of pointers.  src: modding community (BSTScatterTable layout)
struct PointerSet {
    void BSTScatterTableBase_ForEachImpl_3(VisitItem& functor);

    SetIterator begin()
    {
        SetIterator it;
        if (entries) {
            it.entry = entries;
            it.end = entries + capacity;
            it.SkipFree();
        }
        return it;
    }

    SetEntry* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    SetEntry* sentinel;
    uint64_t unk18;
    SetEntry* entries;
};

// Calls the functor for every item of the set until it answers something other than 1 (go on).
void PointerSet::BSTScatterTableBase_ForEachImpl_3(VisitItem& functor)
{
    SetIterator it = begin();
    SetEntry* last = end();
    uint32_t result = 1;
    for (; it.entry != last && result == 1; ++it) {
        result = functor(it.entry->item);
    }
}
}   // namespace f4m_1402dc3b0

// @f4 0x1402dc440
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *,B   bstscattertable.h:1505
namespace f4m_1402dc450 {
// src: PDB 1.10.155
extern "C" const unsigned char DAT_142c496c8[];
// src: PDB 1.10.155
extern "C" const unsigned char DAT_142c49db8[];

class BGSKeyword;

namespace BGSAudio {
    unsigned int GetSoundKeywordPriority(const BGSKeyword& a_keyword);
}

// src: PDB 1.10.155
struct BSTScatterTableEntry {
    const BGSKeyword* Item;
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155
struct BSTScatterTableBase {
    uint32_t unused00;
    uint32_t uiSize;
    uint8_t  pad08[0x18];
    BSTScatterTableEntry* pTable;
};

// src: PDB 1.10.155
struct RankedKeyword {
    uint32_t First;
    const BGSKeyword* Second;
};

// src: PDB 1.10.155
struct ScrapArrayFunctor {
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

// src: PDB 1.10.155
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
};

// src: PDB 1.10.155
struct Lambda {
    BSScrapArray* rankedKeywordA;
};

// src: PDB 1.10.155
struct SetForEachConstShimFunctor {
    const Lambda* rFunctor;
};

// src: PC_PDB_2019 0x1402dc450
void BSTScatterTableBase_ForEachImpl(BSTScatterTableBase* set, const SetForEachConstShimFunctor* aFunctor)
{
    BSTScatterTableEntry* pTable = set->pTable;
    BSTScatterTableEntry* end = nullptr;
    BSTScatterTableEntry* current = nullptr;
    BSTScatterTableEntry* scanEnd = nullptr;
    if (pTable != nullptr) {
        current = set->pTable;
        scanEnd = &pTable[set->uiSize];
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (set->pTable != nullptr)
        end = &pTable[set->uiSize];

    while (current != end) {
        const BGSKeyword* keyword = current->Item;
        const Lambda* rFunctor = aFunctor->rFunctor;
        uint32_t soundKeywordPriority = BGSAudio::GetSoundKeywordPriority(*keyword);
        BSScrapArray* rankedKeywordA = rFunctor->rankedKeywordA;
        uint32_t uiAllocSize = rankedKeywordA->capacity;
        uint32_t priority = soundKeywordPriority;

        ScrapArrayFunctor functor;
        functor.vftable = DAT_142c49db8;
        functor.allocator = rankedKeywordA;

        uint32_t index = rankedKeywordA->AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
            uiAllocSize,
            sizeof(RankedKeyword));
        functor.vftable = DAT_142c496c8;

        if (index != 0xFFFFFFFFu) {
            uint64_t offset = (uint64_t)index * sizeof(RankedKeyword);
            RankedKeyword* slot = reinterpret_cast<RankedKeyword*>(
                reinterpret_cast<char*>(rankedKeywordA->data) + offset);
            if (slot != nullptr) {
                slot->First = priority;
                slot->Second = keyword;
            }
        }

        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_1402dc450

// @f4 0x1402dc560
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:342
namespace f4m_1402dc570 {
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
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_1402dc570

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

// @f4 0x1402dc6b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402dc6c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1402dc6c0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402dc770
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *,B   bstscattertable.h:962
namespace f4m_1402dc780 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_2(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1402dc780

// @f4 0x1402dc830
// QuickSort<BSTTuple<unsigned int,BGSKeyword const *>,<lambda_838ded0595e78ed97ecac11006c7d2d0>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_1402dc840 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1402dc840

// @f4 0x1402dc8b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:438
namespace f4m_1402dc8c0 {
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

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
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1402dc8c0

// @f4 0x1402dca20
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *   bstscattertable.h:438
namespace f4m_1402dca30 {
struct ScatterEntry_1402dca30 {
    uint64_t key;
    ScatterEntry_1402dca30* next;

    ScatterEntry_1402dca30(const uint64_t& newKey, ScatterEntry_1402dca30* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1402dca30;
extern ScatterEntry_1402dca30* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1402dca30* table, ScatterEntry_1402dca30* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1402dca30 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402dca30* sentinel;

    bool SetAt(ScatterEntry_1402dca30* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x1402dca30
bool ScatterTable_1402dca30::SetAt(ScatterEntry_1402dca30* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402dca30* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402dca30(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402dca30* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1402dca30* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1402dca30* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1402dca30(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402dca30), entry, sizeof(ScatterEntry_1402dca30));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1402dca30(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402dca30

// @f4 0x1402dcb50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1058
namespace f4m_1402dcb60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_1402dcb60

// @f4 0x1402dcbe0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *,B   bstscattertable.h:1058
namespace f4m_1402dcbf0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1402dcbf0

// @f4 0x1402dcc90
// BSScrapArray<BSTTuple<unsigned int,BGSKeyword const *> >::BSScrapArray<BSTTuple<unsigned int,BGSKeyword const *> >   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1402dcca0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_1402dcca0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402dcd00
// BSTArray<BSTTuple<unsigned int,BGSKeyword const *>,BSScrapArrayAllocator>::BSTArray<BSTTuple<unsigned int,BGSKeyword const *>,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1402dcd10 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_1402dcd10
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402dcd90
// BSTDefaultScatterTable<unsigned int,BGSSoundDescriptorForm *>::BSTDefaultScatterTable<unsigned int,BGSSoundDescriptorForm *>   bstscattertable.h:1679
namespace f4m_1402dcda0 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1402dcda0

// @f4 0x1402dcdd0
// BSTHashMap<unsigned int,BGSSoundDescriptorForm *,BSTDefaultScatterTable>::BSTHashMap<unsigned int,BGSSoundDescriptorForm *,BSTDefaultScatterTable>   bsthashmap.h:455
namespace f4m_1402dcde0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1402dcde0

// @f4 0x1402dce10
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSSoundDescriptorForm *,BSTDefaultScatterTable<unsigned int,BGSSoundDescriptorForm *> > >::BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSSoundDescriptor   bsthashmap.h:153
namespace f4m_1402dce20 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1402dce20

// @f4 0x1402dce50
// BSTScatterTable<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<unsigned int,BGSSoundDescriptorF   bstscattertable.h:1593
namespace f4m_1402dce60 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1402dce60

// @f4 0x1402dce90
// BSTScatterTable<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatt   bstscattertable.h:1593
namespace f4m_1402dcea0 {
void BSTScatterTableBase_ctor_2(void* apThis);

void* BSTScatterTable_ctor_2(void* apThis)
{
	BSTScatterTableBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1402dcea0

// @f4 0x1402dced0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1012
namespace f4m_1402dcee0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t available;
    uint32_t freeHint;
    const void* sentinel;
    void* allocator;
    Entry* entries;
};

extern const uint32_t DAT_1436e108c;

inline Entry* AllocateEntries(uint32_t capacity)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<Entry*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(Entry) * capacity, 0, false));
}

ScatterTable* BSTScatterTableBase_ctor(ScatterTable* table, uint32_t requestedCapacity)
{
    uint32_t capacity;
    if (requestedCapacity)
    {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requestedCapacity && steps--)
            capacity *= 2;
    }
    else
        capacity = 0;

    table->capacity = capacity;
    table->available = capacity;
    table->freeHint = capacity;
    table->sentinel = &DAT_1436e108c;

    Entry* entries = requestedCapacity ? AllocateEntries(capacity) : 0;
    table->entries = entries;
    if (requestedCapacity && entries)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; --remaining, ++entries)
            entries->next = 0;
    }
    return table;
}
}   // namespace f4m_1402dcee0

// @f4 0x1402dcfd0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *,B   bstscattertable.h:1012
namespace f4m_1402dcfe0 {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char DAT_1436e1088;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor_2(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_1436e1088);
    HashEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace f4m_1402dcfe0

// @f4 0x1402dd210
// BSTSet<BGSKeyword *,BSTScatterTableDefaultHashPolicy>::BSTSet<BGSKeyword *,BSTScatterTableDefaultHashPolicy>   bstset.h:192
namespace f4m_1402dd220 {
void BSTScatterTableBase_ctor_2(void*);

void* BSTSet_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_1402dd220

// @f4 0x1402dd250
// BSTSetBase<BSTSetTraits<BGSKeyword *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::BSTSetBase<BSTSetTraits<BGSKeyword *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocato   bstset.h:60
namespace f4m_1402dd260 {
void BSTScatterTableBase_ctor_2(void*);

void* BSTSetBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_1402dd260

// @f4 0x1402dd2b0
// ConcreteFormFactory<BGSSoundKeywordMapping,148>::ConcreteFormFactory<BGSSoundKeywordMapping,148>   tesform.h:206
namespace f4m_1402dd2c0 {
class TESForm;
class BGSSoundKeywordMapping;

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
ConcreteFormFactory<BGSSoundKeywordMapping, 148>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(148, this);
}
}   // namespace f4m_1402dd2c0

// @f4 0x1402dd370
// BSScrapArray<BSTTuple<unsigned int,BGSKeyword const *> >::~BSScrapArray<BSTTuple<unsigned int,BGSKeyword const *> >
namespace f4m_1402dd380 {
struct BSTTupleUintBGSKeyword;  // BSTTuple<uint,BGSKeyword*>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<uint,BGSKeyword*>, BSScrapArrayAllocator>
struct BSTTupleUintBGSKeywordArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleUintBGSKeywordArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1402dd380

// @f4 0x1402dd3a0
// BSTArray<BSTTuple<unsigned int,BGSKeyword const *>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<unsigned int,BGSKeyword const *>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1402dd3b0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1402dd3b0

// @f4 0x1402dd440
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1024
namespace f4m_1402dd450 {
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
void BSTScatterTableBase_dtor(Collection* object)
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
}   // namespace f4m_1402dd450

// @f4 0x1402dd500
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *,B   bstscattertable.h:1024
namespace f4m_1402dd510 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_2(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1402dd510

// @f4 0x1402dd650
// ConcreteFormFactory<BGSSoundKeywordMapping,148>::~ConcreteFormFactory<BGSSoundKeywordMapping,148>   tesform.h:207
namespace f4m_1402dd660 {
class TESForm;
class BGSSoundKeywordMapping;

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
ConcreteFormFactory<BGSSoundKeywordMapping, 148>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(148);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402dd660

// @f4 0x1402dd7b0
// BSTScatterTableEntry<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1402dd7c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

struct PooledObject
{
    void* vtable;
    uint64_t unk08;
    void* data;
};

// Clears the data pointer and releases the object's memory when the delete flag is set.
PooledObject* BSTScatterTableEntry_scalar_deleting_destructor(PooledObject* object, unsigned int flags)
{
    object->data = 0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402dd7c0

// @f4 0x1402dd800
// BSTScatterTableEntry<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_1402dd810 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<BGSKeyword*, (a set: no value)>: one slot of the hash table.
struct BGSKeywordSetEntry {
    void* key;
    BGSKeywordSetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSKeywordSetEntry* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSKeywordSetEntry* BGSKeywordSetEntry::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1402dd810

// @f4 0x1402dd850
// ConcreteFormFactory<BGSSoundKeywordMapping,148>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402dd860 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundKeywordMapping;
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

ConcreteFormFactory<BGSSoundKeywordMapping, 148>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSSoundKeywordMapping, 148>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundKeywordMapping, 148>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402dd860
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dd8c0
// ConcreteObjectFormFactory<BGSSoundKeywordMapping,148,115,8>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402dd8d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundKeywordMapping;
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

ConcreteFormFactory<BGSSoundKeywordMapping, 148>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSSoundKeywordMapping, 148>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundKeywordMapping, 148>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402dd8d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402dd930
// BGSSoundKeywordMapping::`scalar deleting destructor'
namespace f4m_1402dd940 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* DAT_142c6d9e8[];
void BSTScatterTableBase_dtor(void* apThis);
void BSTScatterTableBase_dtor_2(void* apThis);
void TESForm_dtor(Object* apThis);

Object* BGSSoundKeywordMapping_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c6d9e8;
	BSTScatterTableBase_dtor(&apThis->k58);
	BSTScatterTableBase_dtor_2(&apThis->k28);
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1402dd940

// @f4 0x1402dd9c0
// BSTArray<BSTTuple<unsigned int,BGSKeyword const *>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402dd9d0 {
struct BSTTupleUintBGSKeyword;  // BSTTuple<uint,BGSKeyword*>
class ScrapHeap;

// BSTArray<BSTTuple<uint,BGSKeyword*>, BSScrapArrayAllocator>
struct BSTTupleUintBGSKeywordArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintBGSKeywordArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<uint,BGSKeyword*>) */);
}
}   // namespace f4m_1402dd9d0

// @f4 0x1402dda00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1402dda10 {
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

// BSTScatterTableEntry<uint, BGSSoundDescriptorForm*>: one slot of the hash table.
struct UintBGSSoundDescriptorFormEntry {
    uint32_t key;
    void* value;
    UintBGSSoundDescriptorFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSSoundDescriptorForm*>>
struct UintBGSSoundDescriptorFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSSoundDescriptorFormEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSSoundDescriptorFormEntry), 0, false);
}
}   // namespace f4m_1402dda10

// @f4 0x1402dda50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1402dda60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_1402dda60

// @f4 0x1402ddb20
// BSTArray<BSTTuple<unsigned int,BGSKeyword const *>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402ddb30 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402ddb30

// @f4 0x1402ddbf0
// ConcreteFormFactory<BGSSoundKeywordMapping,148>::Create   tesform.h:210
namespace f4m_1402ddc00 {
class MemoryManager;
class BGSSoundKeywordMapping;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSSoundKeywordMapping* BGSSoundKeywordMapping_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSSoundKeywordMapping, static_cast<ENUM_FORM_ID>(148)> {
public:
    virtual BGSSoundKeywordMapping* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
BGSSoundKeywordMapping* ConcreteFormFactory<BGSSoundKeywordMapping, static_cast<ENUM_FORM_ID>(148)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xa0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return BGSSoundKeywordMapping_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402ddc00

// @f4 0x1402ddc40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402ddc50 {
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
}   // namespace f4m_1402ddc50

// @f4 0x1402ddc80
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_1402ddc90 {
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
}   // namespace f4m_1402ddc90

// @f4 0x1402ddd60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:301
namespace f4m_1402ddd70 {
// One entry of the hash map: key, value, chain link.
struct Entry1402ddd70 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1402ddd70* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1402ddd70 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1402ddd70* sentinel;   // 10 (end of chain)

    Entry1402ddd70* BSTScatterTableKernel_GetAt_2(Entry1402ddd70* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1402ddd70* ScatterTable1402ddd70::BSTScatterTableKernel_GetAt_2(Entry1402ddd70* entries, uint32_t hash, const uint32_t& key)
{
    Entry1402ddd70* result = NULL;
    if (entries != NULL)
    {
        Entry1402ddd70* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1402ddd70

// @f4 0x1402dddc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_1402dddd0 {
// Computes the CRC32 of a 32-bit key (BSCRC32<uint32_t>).
void BSCRC32_GenerateCRC(uint32_t& result, uint32_t key, uint32_t seed);

// One bucket of a BSTScatterTable<uint32_t, void*>.
struct ScatterTableEntry
{
    uint32_t key;              // 00
    void* value;               // 08
    ScatterTableEntry* next;   // 10
};

// A BSTScatterTable keyed by uint32_t with pointer values.
struct PointerScatterTable
{
    bool GetValue(const uint32_t& key, void*& value);

    uint32_t pad00;            // 00
    uint32_t capacity;         // 04
    uint32_t free;             // 08
    uint32_t good;             // 0C
    ScatterTableEntry* sentinel; // 10
    void* allocator;           // 18
    ScatterTableEntry* entries;  // 20
};

// src: reasoned name (BSTScatterTable lookup: CRC32 of the key, bucket walk to the end-of-chain sentinel,
// copies the value out when found).
bool PointerScatterTable::GetValue(const uint32_t& key, void*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    ScatterTableEntry* found = 0;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool result = found != 0;
    if (result) {
        value = found->value;
    }
    return result;
}
}   // namespace f4m_1402dddd0

// @f4 0x1402dde50
// ConcreteFormFactory<BGSSoundKeywordMapping,148>::GetFormID   tesform.h:219
namespace f4m_1402dde60 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundKeywordMapping factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundKeywordMappingFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x94);
}
}   // namespace f4m_1402dde60

// @f4 0x1402dde60
// ConcreteFormFactory<BGSSoundKeywordMapping,148>::GetFormName   tesform.h:215
namespace f4m_1402dde70 {
struct Holder
{
    void* unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(Holder* self)
{
    return self->unk08;
}
}   // namespace f4m_1402dde70

// @f4 0x1402dde70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:236
namespace f4m_1402dde80 {
// BSTScatterTableEntry<uint, BGSSoundDescriptorForm*>: one slot of the hash table.
struct UintBGSSoundDescriptorFormEntry {
    uint32_t key;
    void* value;
    UintBGSSoundDescriptorFormEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSSoundDescriptorForm*: the counts of a hash table.
struct UintBGSSoundDescriptorFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSSoundDescriptorFormEntry* BSTScatterTableKernel_GetNewEntry(UintBGSSoundDescriptorFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSSoundDescriptorFormEntry* UintBGSSoundDescriptorFormEntryKernel::BSTScatterTableKernel_GetNewEntry(UintBGSSoundDescriptorFormEntry* entries)
{
    UintBGSSoundDescriptorFormEntry* entry = nullptr;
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
}   // namespace f4m_1402dde80

// @f4 0x1402dded0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *   bstscattertable.h:236
namespace f4m_1402ddee0 {
struct HashEntry_1402ddee0
{
    uint64_t value;     // 00
    HashEntry_1402ddee0* next;    // 08
};

struct HashTable_1402ddee0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1402ddee0* BSTScatterTableKernel_GetNewEntry_2(HashTable_1402ddee0* table, HashEntry_1402ddee0* entries)
{
    HashEntry_1402ddee0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1402ddee0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1402ddee0

// @f4 0x1402ddf20
// ConcreteObjectFormFactory<BGSSoundKeywordMapping,148,115,8>::GetObjectCategory   tesform.h:235
namespace f4m_1402ddf30 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundKeywordMapping factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundKeywordMappingFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1402ddf30

// @f4 0x1402ddf30
// ConcreteObjectFormFactory<BGSSoundKeywordMapping,148,115,8>::GetObjectName   tesform.h:233
namespace f4m_1402ddf40 {
// ConcreteObjectFormFactory virtual slot 4: returns a stored pointer. // src: RTTI (owner in pack.json)

void* ConcreteObjectFormFactory_GetObjectName(void* self)
{
    return *(void**)((char*)self + 8);
}
}   // namespace f4m_1402ddf40

// @f4 0x1402ddf40
// ConcreteObjectFormFactory<BGSSoundKeywordMapping,148,115,8>::GetObjectType   tesform.h:234
namespace f4m_1402ddf50 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSSoundKeywordMapping factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(115);
}
}   // namespace f4m_1402ddf50

// @f4 0x1402ddf50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:171
namespace f4m_1402ddf60 {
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
}   // namespace f4m_1402ddf60

// @f4 0x1402ddf70
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *   bstscattertable.h:171
namespace f4m_1402ddf80 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1402ddf80 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1402ddf80(const Entry_1402ddf80* a_it, const Entry_1402ddf80* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1402ddf80* BSTScatterTableKernel_GetOccupied_2(Entry_1402ddf80* a_begin, Entry_1402ddf80* a_end)
{
    while (IsEmpty_1402ddf80(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1402ddf80

// @f4 0x1402ddf90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:217
namespace f4m_1402ddfa0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1402ddfa0

// @f4 0x1402ddfb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:215
namespace f4m_1402ddfc0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1402ddfc0

// @f4 0x1402ddfd0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *   bstscattertable.h:217
namespace f4m_1402ddfe0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_3(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1402ddfe0

// @f4 0x1402ddff0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:213
namespace f4m_1402de000 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1402de000

// @f4 0x1402de000
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *   bstscattertable.h:213
namespace f4m_1402de010 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1402de010

// @f4 0x1402de010
// BSTArray<BSTTuple<unsigned int,BGSKeyword const *>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1402de020 {
struct DispatchView1402de020 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1402de020* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView1402de020 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_1402de020

// @f4 0x1402de090
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:148
namespace f4m_1402de0a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1402de0a0

// @f4 0x1402de0a0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *   bstscattertable.h:148
namespace f4m_1402de0b0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402de0b0

// @f4 0x1402de0b0
// BSTScatterTableDefaultKVStorage<unsigned int,BGSSoundDescriptorForm *>::QKey   bstscattertable.h:1615
namespace f4m_1402de0c0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_1402de0c0

// @f4 0x1402de0c0
// BSTScatterTableEntry<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1402de0d0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1402de0d0

// @f4 0x1402de0d0
// BSTScatterTableEntry<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_1402de0e0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_2(void* self) { return self; }
}   // namespace f4m_1402de0e0

// @f4 0x1402de0e0
// BSTSetKeyValuePolicy<BGSKeyword *,BGSKeyword *>::QKey   bstset.h:32
namespace f4m_1402de0f0 {
// Returns the object itself.
void* BSTSetKeyValuePolicy_QKey(void* self) { return self; }
}   // namespace f4m_1402de0f0

// @f4 0x1402de0f0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSSoundDescriptorForm *,BSTDefaultScatterTable<unsigned int,BGSSoundDescriptorForm *> > >::QSize   bsthashmap.h:309
namespace f4m_1402de100 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1402de100

// @f4 0x1402de100
// BSTSetBase<BSTSetTraits<BGSKeyword *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::QSize   bstset.h:91
namespace f4m_1402de110 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTSetBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1402de110

// @f4 0x1402de110
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1243
namespace f4m_1402de120 {
struct Record_1402de120
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_1402de120* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1402de120

// @f4 0x1402de120
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *,B   bstscattertable.h:1243
namespace f4m_1402de130 {
struct Record_1402de130
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_2(const Record_1402de130* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1402de130

// @f4 0x1402de130
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:163
namespace f4m_1402de140 {
// src: reasoned name

extern unsigned char DAT_1436e108c[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e108c;
}
}   // namespace f4m_1402de140

// @f4 0x1402de140
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *   bstscattertable.h:163
namespace f4m_1402de150 {
// src: reasoned name

extern unsigned char DAT_1436e1088[];

void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return DAT_1436e1088;
}
}   // namespace f4m_1402de150

// @f4 0x1402de150
// BSTScatterTableDefaultKVStorage<unsigned int,BGSSoundDescriptorForm *>::QValue   bstscattertable.h:1616
namespace f4m_1402de160 {
struct Accessor
{
    void* unk00;
    void* unk08;
};

void** BSTScatterTableDefaultKVStorage_QValue(Accessor* self)
{
    return &self->unk08;
}
}   // namespace f4m_1402de160

// @f4 0x1402de160
// BSTScatterTableEntry<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1402de170 {
struct Object_1402de170
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* BSTScatterTableEntry_QValue(Object_1402de170* object)
{
    return &object->value;
}
}   // namespace f4m_1402de170

// @f4 0x1402de170
// BSTScatterTableEntry<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_1402de180 {
// Returns the object itself.
void* BSTScatterTableEntry_QValue_2(void* self) { return self; }
}   // namespace f4m_1402de180

// @f4 0x1402de180
// BSTSetKeyValuePolicy<BGSKeyword *,BGSKeyword *>::QValue   bstset.h:33
namespace f4m_1402de190 {
// Returns the object itself.
void* BSTSetKeyValuePolicy_QValue(void* self) { return self; }
}   // namespace f4m_1402de190

// @f4 0x1402de190
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402de1a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void BSTScatterTableBase_Rehash_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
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
                BSTScatterTableKernel_SetAt_3(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402de1a0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402de2a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *,B   bstscattertable.h:916
namespace f4m_1402de2b0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_1402de2b0
{
    unsigned __int64 key;
    Entry_FUN_1402de2b0* next;
};

struct Table_FUN_1402de2b0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1402de2b0* entries;
};

void BSTScatterTableKernel_SetAt_4(Table_FUN_1402de2b0* table, Entry_FUN_1402de2b0* entries, unsigned int hash, Entry_FUN_1402de2b0* source);

void BSTScatterTableBase_Rehash(Table_FUN_1402de2b0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1402de2b0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1402de2b0* entries = (Entry_FUN_1402de2b0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1402de2b0), 0, false);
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
        Entry_FUN_1402de2b0* e = oldEntries;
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
}   // namespace f4m_1402de2b0

// @f4 0x1402de410
// BSTArray<BGSKeyword const *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1402de420 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1402de420

// @f4 0x1402de460
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:370
namespace f4m_1402de470 {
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1402de470

// @f4 0x1402de5b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *   bstscattertable.h:370
namespace f4m_1402de5c0 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_4(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1402de5c0

// @f4 0x1402de750
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSSoundDescriptorForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1077
namespace f4m_1402de760 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1402de760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402de760* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_1402de760* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_1402de760* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_1402de760

// @f4 0x1402de7e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword *,BGSKeyword *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSKeyword *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSKeyword *,B   bstscattertable.h:1077
namespace f4m_1402de7f0 {
struct HashMap_1402de7f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1402de7f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402de7f0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_1402de7f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402de7f0

// @f4 0x1402de8d0
// BSTArray<BSTTuple<unsigned int,BGSKeyword const *>,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_1402de8e0 {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* out, uint32_t itemSize);

struct FUN_1402de8e0_Struct {
    uint64_t unk00;
    uint8_t* data;
};

extern "C" void BSTArray_Swap(FUN_1402de8e0_Struct* self, uint32_t destIndex, uint32_t srcIndex)
{
    uint8_t* base = self->data;
    void* dest = base + (static_cast<uint64_t>(destIndex) << 4);
    void* src = base + (static_cast<uint64_t>(srcIndex) << 4);
    uint8_t out[16];
    BSTArrayInternal_SwapElements(dest, src, out, 0x10);
}
}   // namespace f4m_1402de8e0

// @f4 0x1402dea50
// BSTArrayInternal::SwapItems<BSTTuple<unsigned int,BGSKeyword const *>,16>::Swap   bstarray.inl:1231
namespace f4m_1402dea60 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace f4m_1402dea60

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
