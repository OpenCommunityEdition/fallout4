#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x1404bea80
// BGSSoundDescriptorForm::BGSSoundDescriptorForm   bgssounddescriptorform.cpp:121
namespace f4m_1404bea90 {
// A form that describes a sound; only the fields this constructor writes.
// src: RTTI (??_7BGSSoundDescriptorForm@@6B@)
struct BGSSoundDescriptorForm
{
    void* vtable;                 // 0x00
    unsigned char unknown08[0x12]; // 0x08
    unsigned char field1a;        // 0x1a
    unsigned char unknown1b[5];   // 0x1b
    void* field20;                // 0x20
    void* field28;                // 0x28

    BGSSoundDescriptorForm();
};

extern "C" unsigned char DAT_142c921a8[];  // src: RTTI - BGSSoundDescriptorForm vtable
extern "C" unsigned char DAT_142c92400[];  // src: reasoned name - default sound data
extern "C" void TESForm_ctor(void* form);

// Constructs the form: initializes the base form, installs the vtable and the
// default sound data.
// src: RTTI (??_7BGSSoundDescriptorForm@@6B@)
BGSSoundDescriptorForm::BGSSoundDescriptorForm()
{
    TESForm_ctor(this);
    this->vtable = DAT_142c921a8;
    this->field20 = DAT_142c92400;
    this->field28 = 0;
    this->field1a = 0x84;
}
}   // namespace f4m_1404bea90

// @f4 0x1404beac0
// BGSSoundDescriptorForm::~BGSSoundDescriptorForm   bgssounddescriptorform.cpp:127
namespace f4m_1404bead0 {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
};
extern void* DAT_142c921a8[];
extern void* DAT_142c92400[];
void BGSSoundDescriptorForm_ClearData(Object* apThis);
extern void* DAT_142c6c228[];
void TESForm_dtor(Object* apThis);

void BGSSoundDescriptorForm_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c921a8;
	apThis->pVtable20 = DAT_142c92400;
	BGSSoundDescriptorForm_ClearData(apThis);
	apThis->pVtable20 = DAT_142c6c228;
	TESForm_dtor(apThis);
}
}   // namespace f4m_1404bead0

// @f4 0x1404beb10
// BGSSoundDescriptorForm::InitItemImpl   bgssounddescriptorform.cpp:198
namespace f4m_1404beb20 {
extern "C" void TESForm_SetInitialized(void* self, uint8_t flag);

struct FUN_1404beb20_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void BGSSoundDescriptorForm_InitItemImpl(FUN_1404beb20_Struct* self)
{
    uint32_t flags = self->unk10;
    uint8_t bit = static_cast<uint8_t>(flags >> 3) & 1;
    if (bit != 0) {
        return;
    }
    void* obj = self->unk28;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*VFunc)(void*, void*);
        VFunc func = reinterpret_cast<VFunc>(vtable[5]);
        func(obj, self);
    }
    TESForm_SetInitialized(self, 1);
}
}   // namespace f4m_1404beb20

// @f4 0x1404beb50
// BGSSoundDescriptorForm::ClearData   bgssounddescriptorform.cpp:185
namespace f4m_1404beb60 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

class BGSSoundDescriptor
{
public:
    virtual ~BGSSoundDescriptor();
    virtual void Vf08();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual void Vf28();
    virtual void Vf30();
    virtual unsigned int GetType() const;
};

template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;
    virtual void Destroy(T* apObject) const;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key Key;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(Key aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xc];
    unsigned int uiCapacity;          // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;                 // +18
    char pad20[0xe0 - 0x20];
    Entry* pEntries;                  // +E0
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BGSSoundDescriptor>, 8, BSTSingletonImplicit> SoundDescriptorFactory;

class BGSSoundDescriptorForm
{
public:
    virtual ~BGSSoundDescriptorForm();
    virtual void ClearData();

    char pad08[0x28 - 0x08];
    BGSSoundDescriptor* pImpl;        // +28
};

// src: PC_PDB_2019 0x1404beb60
void BGSSoundDescriptorForm::ClearData()
{
    if (pImpl)
    {
        const unsigned int uiType = pImpl->GetType();
        BGSSoundDescriptor* pObject = pImpl;
        const SoundDescriptorFactory::Entry* pEntry = BSTSingletonImplicit<SoundDescriptorFactory>::QInstance().Find(uiType);
        if (pEntry)
        {
            const IBSTCreator<BGSSoundDescriptor>* pCreator = pEntry->pValue;
            if (pCreator)
                pCreator->Destroy(pObject);
        }
        pImpl = 0;
    }
}
}   // namespace f4m_1404beb60

// @f4 0x1404bec20
// BGSSoundDescriptorForm::Load   bgssounddescriptorform.cpp:215
namespace f4m_1404bec30 {
// src: RTTI (BGSSoundDescriptorForm, vtable slot 9). Loads a sound descriptor
// form from the plugin file: reads every chunk, creates the descriptor from
// its type and records the descriptor's category in a global set.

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

void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

static inline uint32_t HashKey(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

class BSSoundDescriptor
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void LoadData(TESFile* file);

    uint64_t unk08;
    uint32_t category;           // +0x10
};

class DescriptorCreator
{
public:
    virtual void V00(); virtual BSSoundDescriptor* Create();
};

struct CreatorEntry
{
    uint32_t key;
    uint32_t pad04;
    DescriptorCreator* creator;  // +0x08
    CreatorEntry* next;          // +0x10
};

struct DescriptorFactory
{
    CreatorEntry* Find(const uint32_t& key)
    {
        uint32_t hash = HashKey(key);
        CreatorEntry* result = 0;
        if (entries) {
            CreatorEntry* entry = &entries[size_t(hash) & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;           // +0x0c
    uint32_t freeCount;          // +0x10
    uint32_t freeIndex;          // +0x14
    CreatorEntry* sentinel;      // +0x18
    uint64_t unk20[24];
    CreatorEntry* entries;       // +0xe0
};

struct CategoryEntry
{
    uint32_t key;
    uint32_t pad04;
    CategoryEntry* next;         // +0x08
};

struct CategorySet
{
    void BSTScatterTableBase_Rehash();

    CategoryEntry* GetFreeEntry()
    {
        CategoryEntry* result = 0;
        if (freeCount) {
            do {
                freeIndex = (freeIndex - 1) & (capacity - 1);
                CategoryEntry* entry = &entries[freeIndex];
                if (!entry->next)
                    result = entry;
            } while (!result);
            --freeCount;
        }
        return result;
    }

    uint32_t unk00;
    uint32_t capacity;           // +0x04
    uint32_t freeCount;          // +0x08
    uint32_t freeIndex;          // +0x0c
    CategoryEntry* sentinel;     // +0x10
    uint64_t unk18;
    CategoryEntry* entries;      // +0x20
};

extern CategorySet DAT_1436effd0;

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

    uint64_t unk08[4];
};

class BGSSoundDescriptorForm : public SoundFormPart
{
public:
    bool BGSSoundDescriptorForm_Load(TESFile* file);

    BSSoundDescriptor* descriptor;   // +0x28
};

int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void    MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    Template_Items_Load(void* objectTemplate, TESFile* file);
DescriptorFactory* BSTSingletonImplicit_QInstance();

bool BGSSoundDescriptorForm::BGSSoundDescriptorForm_Load(TESFile* file)
{
    bool ok = true;
    TESForm_LoadForm(file);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        switch (chunk) {
        case 'DNBO':
            LoadBounds(file);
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
        case 'DAMV':
            TESForm_LoadVMData(file);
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
        case 'PCTS':
            TESForm_LoadSoundTagComponent(file);
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'MANC':
            {
                uint32_t type = 0;
                TESFile_GetChunkData(file, &type, 4);
                BSSoundDescriptor* created = 0;
                CreatorEntry* found = BSTSingletonImplicit_QInstance()->Find(type);
                if (found) {
                    DescriptorCreator* creator = found->creator;
                    if (creator)
                        created = creator->Create();
                }
                descriptor = created;
                if (created) {
                if (TESFile_NextChunk(file))
                    descriptor->LoadData(file);
                uint32_t key = descriptor->category;
                if (!key)
                    break;
                CategorySet* set = &DAT_1436effd0;
                uint32_t hash = HashKey(key);
                for (;;) {
                    CategoryEntry* table = set->entries;
                    if (table) {
                        CategoryEntry* bucket = &table[size_t(hash) & (set->capacity - 1)];
                        if (!bucket->next) {
                            CategoryEntry* end = set->sentinel;
                            bucket->key = key;
                            bucket->next = end;
                            --set->freeCount;
                            goto inserted;
                        }
                        CategoryEntry* entry = bucket;
                        do {
                            if (entry->key == key)
                                goto inserted;
                            entry = entry->next;
                        } while (entry != set->sentinel);
                        CategoryEntry* freeEntry = set->GetFreeEntry();
                        if (freeEntry) {
                            CategoryEntry* home = &table[size_t(HashKey(bucket->key)) & (set->capacity - 1)];
                            if (bucket == home) {
                                CategoryEntry* next = bucket->next;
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
                } else {
                    ok = false;
                }
            }
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return ok;
}
}   // namespace f4m_1404bec30

// @f4 0x1404bf020
// BGSSoundDescriptorForm::InitSDM   bgssounddescriptorform.cpp:106
namespace f4m_1404bf030 {
extern uint8_t DAT_1436efff8;
void* MainStatus_RegisterForStageEvents(void*);

void* BGSSoundDescriptorForm_InitSDM(void) {
    return MainStatus_RegisterForStageEvents(&DAT_1436efff8);
}
}   // namespace f4m_1404bf030

// @f4 0x1404bf040
// BGSSoundDescriptorForm::GetClassFormType   bgssounddescriptorform.cpp:114
namespace f4m_1404bf050 {
// Returns the fixed size of the buffer this class family allocates.
int32_t BGSSoundDescriptorForm_GetClassFormType()
{
    return 0x84;
}
}   // namespace f4m_1404bf050

// @f4 0x1404bf050
// BGSSoundDescriptorForm::GetMaxAudibleDistance   bgssounddescriptorform.cpp:274
namespace f4m_1404bf060 {
class FUN_1404bf060_Source
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();    virtual float GetValue(); // 0x40
};

// Reasoned: the value of the source at 0x28, or 0.
struct FUN_1404bf060_Owner
{
    float BGSSoundDescriptorForm_GetMaxAudibleDistance() const;

    uint8_t               unk00[0x28];
    FUN_1404bf060_Source* source; // 0x28
};

float FUN_1404bf060_Owner::BGSSoundDescriptorForm_GetMaxAudibleDistance() const
{
    if (source)
        return source->GetValue();
    return 0.0f;
}
}   // namespace f4m_1404bf060

// @f4 0x1404bf070
// BGSSoundDescriptorForm::GetIsLoop   bgssounddescriptorform.cpp:278
namespace f4m_1404bf080 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual bool Check() = 0;  // vtable +0x48
};

// An object with an optional part at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Part* part;

    bool BGSSoundDescriptorForm_GetIsLoop() const;
};

// True when there is a part and it says yes.
bool Owner::BGSSoundDescriptorForm_GetIsLoop() const
{
    return part && part->Check();
}
}   // namespace f4m_1404bf080

// @f4 0x1404bf0a0
// BGSSoundDescriptorForm::HasChildForm   bgssounddescriptorform.cpp:288
namespace f4m_1404bf0b0 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual bool Check() = 0;  // vtable +0x50
};

// An object with an optional part at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Part* part;

    bool BGSSoundDescriptorForm_HasChildForm() const;
};

// True when there is a part and it says yes.
bool Owner::BGSSoundDescriptorForm_HasChildForm() const
{
    return part && part->Check();
}
}   // namespace f4m_1404bf0b0

// @f4 0x1404bf0d0
// BGSSoundDescriptorForm::SetFormEditorID   bgssounddescriptorform.cpp:299
namespace f4m_1404bf0e0 {
class BGSSoundDescriptorForm;

void BGSAudio_RegisterSoundForm(const char* editorID, BGSSoundDescriptorForm* descriptor);

// src: BGSSoundDescriptorForm primary vtable and TESForm::SetFormEditorID.
bool SetSoundDescriptorFormEditorID(BGSSoundDescriptorForm* descriptor, const char* editorID)
{
    BGSAudio_RegisterSoundForm(editorID, descriptor);
    return true;
}
}   // namespace f4m_1404bf0e0

// @f4 0x1404bf0f0
// BGSSoundDescriptorForm::DoAudibilityTest   bgssounddescriptorform.cpp:171
namespace f4m_1404bf100 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool BGSSoundDescriptorForm_DoAudibilityTest() const;
};

// True when there is a part and it says yes.
bool Owner::BGSSoundDescriptorForm_DoAudibilityTest() const
{
    return part && part->Check();
}
}   // namespace f4m_1404bf100

// @f4 0x1404bf120
// BGSSoundDescriptorForm::DoResolve   bgssounddescriptorform.cpp:137
namespace f4m_1404bf130 {
struct FUN_1404bf130_Out
{
    uint8_t  unk00[0xc];
    uint32_t value; // 0x0c
};

class FUN_1404bf130_Handler
{
public:
    virtual void Unk00();
    virtual bool Handle(FUN_1404bf130_Out* out); // 0x08
};

// Reasoned: the record holding this part at 0x0c stores a value at 0x00.
struct FUN_1404bf130_Outer
{
    uint32_t value;
};

// Fills in the record's value and asks the handler (at 0x08); false without a handler.
struct FUN_1404bf130_Inner
{
    bool BGSSoundDescriptorForm_DoResolve(FUN_1404bf130_Out* out);

    uint64_t                unk00;
    FUN_1404bf130_Handler* handler; // 0x08
};

bool FUN_1404bf130_Inner::BGSSoundDescriptorForm_DoResolve(FUN_1404bf130_Out* out)
{
    if (handler)
    {
        out->value = reinterpret_cast<const FUN_1404bf130_Outer*>(reinterpret_cast<const char*>(this) - 0xc)->value;
        return handler->Handle(out);
    }
    return false;
}
}   // namespace f4m_1404bf130

// @f4 0x1404bf150
// BGSSoundDescriptorForm::DoMultiResolve   bgssounddescriptorform.cpp:162
namespace f4m_1404bf160 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual bool Check() = 0;  // vtable +0x10
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool BGSSoundDescriptorForm_DoMultiResolve() const;
};

// True when there is a part and it says yes.
bool Owner::BGSSoundDescriptorForm_DoMultiResolve() const
{
    return part && part->Check();
}
}   // namespace f4m_1404bf160

// @f4 0x1404bf180
// BGSSoundDescriptorForm::DoGetMultiResolves   bgssounddescriptorform.cpp:177
namespace f4m_1404bf190 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check() = 0;  // vtable +0x20
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool BGSSoundDescriptorForm_DoGetMultiResolves() const;
};

// True when there is a part and it says yes.
bool Owner::BGSSoundDescriptorForm_DoGetMultiResolves() const
{
    return part && part->Check();
}
}   // namespace f4m_1404bf190

// @f4 0x1404bf1b0
// <lambda_68d59e00fcddde731dafbe3e580a88eb>::operator()   bgssounddescriptorform.cpp:62
namespace f4m_1404bf1c0 {
struct PlayableForm;
struct PlaybackManager;
struct PlaybackCallback;
struct CommandContext;

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t type;
};

struct PlaybackForm : Form
{
    void* playableVtable;

    PlayableForm* Playable() { return reinterpret_cast<PlayableForm*>(&playableVtable); }
};

Form* TESForm_GetFormByNumericID(uint32_t formId);
PlaybackManager* BSAudioManager_QInstance();
void BSAudioManager_PrecacheDescriptor(PlaybackManager* manager, PlayableForm* playable, float delay, uint32_t flags, PlaybackCallback* callback);

uint32_t lambda_68d59e00_op_call(CommandContext*, uint32_t formId)
{
    Form* form = TESForm_GetFormByNumericID(formId);
    if (form && form->type == 0x84)
    {
        PlayableForm* playable = static_cast<PlaybackForm*>(form)->Playable();
        BSAudioManager_PrecacheDescriptor(BSAudioManager_QInstance(), playable, 0.0f, 0x200, 0);
    }
    return 1;
}
}   // namespace f4m_1404bf1c0

// @f4 0x1404bf210
// <lambda_68d59e00fcddde731dafbe3e580a88eb>::<helper_func_cdecl>   bgssounddescriptorform.cpp:62
namespace f4m_1404bf220 {
struct Object;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
};

Object* TESForm_GetFormByNumericID();
void* BSAudioManager_QInstance();
void BSAudioManager_PrecacheDescriptor(void*, void*, float, int, __int64);

uint32_t lambda_68d59e00()
{
    Object* result = (Object*)TESForm_GetFormByNumericID();
    if (result != 0 && result->m1a == 0x84)
    {
        BSAudioManager_PrecacheDescriptor((BSAudioManager_QInstance()), &result->m20, 0.0f, 0x200, 0);
    }
    return 1;
}
}   // namespace f4m_1404bf220

// @f4 0x1404bf280
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_68d59e00fcddde731dafbe3e580a88eb> >   bstset.h:102
namespace f4m_1404bf290 {
void BSTScatterTableBase_ForEachImpl(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1404bf290

// @f4 0x1404bf2a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1505
namespace f4m_1404bf2b0 {
// src: PC_PDB_2019 0x1404bf2b0
class BSISoundDescriptor { public: struct ExtraResolutionData; };
class TESForm {
public:
    char formState[0x1a];
    unsigned char type;
    char remaining[5];
    static TESForm* GetFormByNumericID(unsigned id);
};
class SoundDescriptorForm : public TESForm { public: BSISoundDescriptor descriptor; };
class BSAudioManager {
public:
    void PrecacheDescriptor(const BSISoundDescriptor&, float, unsigned, BSISoundDescriptor::ExtraResolutionData*);
};
BSAudioManager* BSAudioManager_QInstance();
struct FormEntry { unsigned id; FormEntry* next; };
struct Iterator {
    FormEntry* current;
    FormEntry* end;
    Iterator() : current(0), end(0) {}
    void Start(FormEntry* first, FormEntry* last) {
        current = first;
        end = last;
        bool found = false;
        while (!found && current < end) {
            if (current->next) found = true;
            else ++current;
        }
    }
    void Advance() { do { ++current; } while (current < end && !current->next); }
};
struct FormSet {
    unsigned freeCount;
    unsigned capacity;
    char tableState[24];
    FormEntry* entries;
    void BSTScatterTableBase_ForEachImpl(const void* functor) const;
};
void FormSet::BSTScatterTableBase_ForEachImpl(const void*) const {
    Iterator it;
    if (entries) it.Start(entries, entries + capacity);
    FormEntry* stop = entries ? entries + capacity : 0;
    while (it.current != stop) {
        TESForm* form = TESForm::GetFormByNumericID(it.current->id);
        if (form && form->type == 0x84)
            BSAudioManager_QInstance()->PrecacheDescriptor(static_cast<SoundDescriptorForm*>(form)->descriptor, 0.0f, 0x200, 0);
        it.Advance();
    }
}
}   // namespace f4m_1404bf2b0

// @f4 0x1404bf4e0
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_68d59e00fcddde731dafbe3e580a88eb> >::operator()   bstset.h:155
namespace f4m_1404bf4f0 {
// The object looked up from the id.  src: reasoned name
struct LookedUpObject {
    char pad00[0x1a];
    uint8_t type;        // +0x1a
    char pad1b[5];
    char field20;        // +0x20
};

// The key holding the numeric id.  src: reasoned name
struct IdKey {
    uint32_t value;      // +0x00
};

extern "C" LookedUpObject* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* BSAudioManager_QInstance();
extern "C" void BSAudioManager_PrecacheDescriptor(void* manager, void* target, float delta, uint32_t flags, uint64_t extra);

// Looks the id up and, for the expected type, schedules the update.
// src: reasoned name
int32_t BSTSetBase_SetForEachConstShimFunctor_op_call(void* unused, const IdKey* key)
{
    LookedUpObject* object = TESForm_GetFormByNumericID(key->value);
    if (object != NULL && object->type == 0x84)
        BSAudioManager_PrecacheDescriptor(BSAudioManager_QInstance(), &object->field20, 0.0f, 0x200, 0);

    return 1;
}
}   // namespace f4m_1404bf4f0

// @f4 0x1404bf620
// `anonymous namespace'::AlternatesInitializer::`scalar deleting destructor'
namespace f4m_1404bf630 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4df38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AlternatesInitializer_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4df38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1404bf630

// @f4 0x1404bf670
// BGSSoundDescriptorForm::`scalar deleting destructor'
namespace f4m_1404bf680 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BGSSoundDescriptorForm (src: RTTI)
struct BGSSoundDescriptorForm {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableBSISoundDescriptor;
};

// src: RTTI vtable ??_7BSISoundDescriptor@@6B@
extern const void* const DAT_142c6c228[];
// src: RTTI vtable ??_7BGSSoundDescriptorForm@@6B@
extern const void* const DAT_142c921a8[];
// src: RTTI vtable ??_7BGSSoundDescriptorForm@@6BBSISoundDescriptor@@@
extern const void* const DAT_142c92400[];
void BGSSoundDescriptorForm_ClearData(void* object);
void TESForm_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BGSSoundDescriptorForm vtable)
BGSSoundDescriptorForm* BGSSoundDescriptorForm_ScalarDeletingDestructor(BGSSoundDescriptorForm* object, uint32_t flags)
{
    object->vtable = DAT_142c921a8;
    object->vtableBSISoundDescriptor = DAT_142c92400;
    BGSSoundDescriptorForm_ClearData(object);
    object->vtableBSISoundDescriptor = DAT_142c6c228;
    TESForm_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404bf680

// @f4 0x1404bf6f0
// BSTCreateFactoryManager<unsigned int,BGSSoundDescriptor,8>::Create   bstcreatefactory.h:79
namespace f4m_1404bf700 {
class BSFixedString;
class FactoryManager_1404bf700;

class FactoryCreator_1404bf700
{
public:
    virtual ~FactoryCreator_1404bf700();
    virtual void* Create();
};

FactoryManager_1404bf700* BSTSingletonImplicit_QInstance();
FactoryCreator_1404bf700* BSTFactoryManager_GetFactory(FactoryManager_1404bf700* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1404bf700(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1404bf700* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1404bf700

// @f4 0x1404bf730
// ConcreteFormFactory<BGSSoundDescriptorForm,132>::Create   tesform.h:210
namespace f4m_1404bf740 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

extern const void* DAT_142c921a8[];
extern const void* DAT_142c92400[];

// A TESForm (0x20 bytes) followed by its BSISoundDescriptor interface.  src: RTTI
class BGSSoundDescriptorForm {
public:
    const void* const* vtable;
    void* unk08;
    uint32_t unk10;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    const void* const* soundDescriptorVtable;
    void* impl;
};

void TESForm_ctor(BGSSoundDescriptorForm* form);

// The factory that creates the forms of one type.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory {
public:
    virtual T* DoCreate();
};

// Allocates and constructs a BGSSoundDescriptorForm (form type 0x84).
// src: RTTI (slot 1 of the ConcreteFormFactory<BGSSoundDescriptorForm,132> vtable; named like its siblings)
template <>
BGSSoundDescriptorForm* ConcreteFormFactory<BGSSoundDescriptorForm, 132>::DoCreate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    BGSSoundDescriptorForm* form = static_cast<BGSSoundDescriptorForm*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(BGSSoundDescriptorForm), 0, false));
    if (form) {
        TESForm_ctor(form);
        form->impl = 0;
        form->vtable = DAT_142c921a8;
        form->formType = 0x84;
        form->soundDescriptorVtable = DAT_142c92400;
        return form;
    }
    return 0;
}
}   // namespace f4m_1404bf740

// @f4 0x1404bf9b0
// BGSSoundDescriptor::GetIsLoop   bgssounddescriptor.h:103
namespace f4m_1404bf9c0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void BGSSoundDescriptor_GetIsLoop(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace f4m_1404bf9c0

// @f4 0x1404bf9c0
// BGSSoundDescriptor::GetMaxAudibleDistance   bgssounddescriptor.h:102
namespace f4m_1404bf9d0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void BGSSoundDescriptor_GetMaxAudibleDistance(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_1404bf9d0

// @f4 0x1404bf9d0
// BSISoundDescriptor::GetMultiResolves   bsisounddescriptor.h:115
namespace f4m_1404bf9e0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void BSISoundDescriptor_GetMultiResolves(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_1404bf9e0

// @f4 0x1404bfa10
// BGSSoundDescriptor::GetType   bgssounddescriptor.h:100
namespace f4m_1404bfa20 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void BGSSoundDescriptor_GetType(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s7();
    return;
}
}   // namespace f4m_1404bfa20

// @f4 0x1404bfa20
// BGSSoundDescriptor::HasChildForm   bgssounddescriptor.h:109
namespace f4m_1404bfa30 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void BGSSoundDescriptor_HasChildForm(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s10();
    return;
}
}   // namespace f4m_1404bfa30

// @f4 0x1404bfa50
// BSISoundDescriptor::MultiResolve   bsisounddescriptor.h:109
namespace f4m_1404bfa60 {
template <class T>
class BSScrapArray;

// src: PC_PDB_2019 0x1404bfa60
class BSISoundDescriptor
{
public:
    struct Resolution;
    struct ExtraResolutionData;

    bool MultiResolve(BSScrapArray<Resolution>& arResolutionA, ExtraResolutionData* apData) const;

    // src: reasoned from the third virtual slot and the resolution arguments
    virtual ~BSISoundDescriptor();
    virtual bool Resolve(Resolution& arResolution, ExtraResolutionData* apData) const = 0;
    virtual bool DoMultiResolve(BSScrapArray<Resolution>& arResolutionA, ExtraResolutionData* apData) const = 0;
};

// src: PC_PDB_2019 0x1404bfa60
bool BSISoundDescriptor::MultiResolve(BSScrapArray<Resolution>& arResolutionA, ExtraResolutionData* apData) const
{
    return DoMultiResolve(arResolutionA, apData);
}
}   // namespace f4m_1404bfa60

// @f4 0x1404bfa60
// `anonymous namespace'::AlternatesInitializer::ProcessEvent   bgssounddescriptorform.cpp:51
namespace f4m_1404bfa70 {
// addr: 0x1404bfa70
// src: reasoned; PC_PDB_2019 0x1404bfa70 (anonymous namespace AlternatesInitializer::ProcessEvent)

// The game's memory manager and the fence that tells whether it has been initialised.
class MemoryManager_1404bfa70
{
public:
    void Deallocate(void* pMemory, bool aligned);
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

extern MemoryManager_1404bfa70 DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(char* pBuffer, unsigned int* pFence);
extern "C" void MemoryManager_Deallocate(void* pManager, void* pMemory, bool aligned);
extern unsigned int DAT_1438cce00;

// The thread's current state slot.
extern __declspec(thread) unsigned int etMemContextS;

// Sets the thread's state for the scope and puts the old one back on the way out.
struct StateGuard_1404bfa70
{
    unsigned int m_saved;
    StateGuard_1404bfa70(unsigned int aState) throw() : m_saved(etMemContextS) { etMemContextS = aState; }
    ~StateGuard_1404bfa70() throw() { etMemContextS = m_saved; }
};

// The set walker and the scatter table's trivial element destructor, both compiled
// out of line in this build.
extern "C" void BSTScatterTableBase_ForEachImpl(const void* aTable, const void* aShim);
extern "C" void BSTScatterTableKernel_NoOpFunctor(const unsigned int& aKey, const unsigned int& aValue);

// One slot of the alternate-forms set: the form id is both the key and the value of
// the set, and the link is null while the slot is unused.
struct AlternateSetEntry_1404bfa70
{
    unsigned int m_id;      // 0x00
    void* m_next;           // 0x08
};

// The storage of BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy>: the hash
// policy has no state, so the scatter table is the whole object.
class AlternateSet_1404bfa70
{
public:
    template <class Functor>
    void ForEach(const Functor& aFunctor) const
    {
        const Functor* pFunctor = &aFunctor;
        BSTScatterTableBase_ForEachImpl(this, &pFunctor);
    }

    unsigned int m_size;            // 0x00
    unsigned int m_capacity;        // 0x04  slot count, a power of two
    unsigned int m_free;            // 0x08
    unsigned int m_limit;           // 0x0c
    void* m_chainEnd;               // 0x10
    unsigned char m_pad18[8];       // 0x18
    AlternateSetEntry_1404bfa70* m_entries;   // 0x20  slot array
};

extern AlternateSet_1404bfa70 DAT_1436effd0;

// What the visit does with one id. Its body belongs to the walker's instantiation,
// so only the empty functor is built here.
struct AlternateVisitor_1404bfa70
{
    void operator()(const unsigned int& aID) const;
};

namespace MainStatus
{
    // The main loop's stage, and the event that reports a stage change.
    struct StageEvent_1404bfa70
    {
        enum AppStage_1404bfa70
        {
            kNone = 0,
            kPreLoad = 1,
            kPostLoad = 2
        };

        AppStage_1404bfa70 eStage;    // 0x00
    };
}

enum BSEventNotifyControl_1404bfa70
{
    kContinue = 0,
    kStop = 1
};

template <class T>
class BSTEventSource_1404bfa70;

// Watches the main loop's stage: when the game has finished loading, drop the set
// of alternate sound descriptors and give its slots back.
class AlternatesInitializer_1404bfa70
{
public:
    virtual BSEventNotifyControl_1404bfa70 AlternatesInitializer_ProcessEvent(const MainStatus::StageEvent_1404bfa70& akEvent,
                                              BSTEventSource_1404bfa70<MainStatus::StageEvent_1404bfa70>* apSource);
};

BSEventNotifyControl_1404bfa70 AlternatesInitializer_1404bfa70::AlternatesInitializer_ProcessEvent(const MainStatus::StageEvent_1404bfa70& akEvent,
                                                         BSTEventSource_1404bfa70<MainStatus::StageEvent_1404bfa70>* apSource)
{
    StateGuard_1404bfa70 guard(0x2Fu);

    if (akEvent.eStage == MainStatus::StageEvent_1404bfa70::kPostLoad)
    {
        DAT_1436effd0.ForEach(AlternateVisitor_1404bfa70());

        AlternateSet_1404bfa70& table = DAT_1436effd0;
        if (table.m_entries)
        {
            AlternateSetEntry_1404bfa70* slot = table.m_entries;
            unsigned int remaining = table.m_capacity;
            while (remaining != 0)
            {
                --remaining;
                if (slot->m_next)
                {
                    BSTScatterTableKernel_NoOpFunctor(slot->m_id, slot->m_id);
                    slot->m_next = 0;
                }
                ++slot;
            }

            slot = table.m_entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, slot, false);
            table.m_entries = 0;
            table.m_capacity = 0;
        }
        else
            table.m_capacity = 0;
        table.m_free = 0;
        table.m_limit = 0;
    }

    return kContinue;
}
}   // namespace f4m_1404bfa70

// @f4 0x1429d0820
// `anonymous namespace'::`dynamic initializer for 'AlternatesA''   bgssounddescriptorform.cpp:41
namespace f4m_1429d0830 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_f(void (*)());
void destroy_AlternatesA();

void init_AlternatesA()
{
    atexit_f(destroy_AlternatesA);
}
}   // namespace f4m_1429d0830

// @f4 0x1429d0830
// `anonymous namespace'::`dynamic initializer for 'sSoundDescriptorFactory''   bgssounddescriptorform.cpp:38
namespace f4m_1429d0840 {
extern void* sSoundDescriptorFactory_f;
extern void* DAT_142c92488[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sSoundDescriptorFactory();
int atexit_f(void (*apFunc)());

void init_sSoundDescriptorFactory()
{
	IFormFactory_RegisterFormFactory(0x84, &sSoundDescriptorFactory_f);
	sSoundDescriptorFactory_f = DAT_142c92488;
	atexit_f(destroy_sSoundDescriptorFactory);
}
}   // namespace f4m_1429d0840

// @f4 0x1429d0860
// `anonymous namespace'::`dynamic initializer for 's_AltsIniter''   bgssounddescriptorform.cpp:76
namespace f4m_1429d0870 {
void destroy_s_AltsIniter();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1436efff8 is statically initialised with the `anonymous namespace'::AlternatesInitializer vtable)
// Registers the exit-time destructor of that `anonymous namespace'::AlternatesInitializer object.
int RegisterExitDestructor_AlternatesInitializer()
{
    return atexit_f(destroy_s_AltsIniter);
}
}   // namespace f4m_1429d0870

// @f4 0x142b6bf60
// `anonymous namespace'::`dynamic atexit destructor for 'AlternatesA''
namespace f4m_142b6bf70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436effd0;
void BSTScatterTableBase_dtor(void *object);

void destroy_AlternatesA() { BSTScatterTableBase_dtor(&DAT_1436effd0); }
}   // namespace f4m_142b6bf70

// @f4 0x142b6bfa0
// `anonymous namespace'::`dynamic atexit destructor for 's_AltsIniter''
namespace f4m_142b6bfb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4df38;
extern void* DAT_1436efff8;

void destroy_s_AltsIniter_2()
{
    DAT_1436efff8 = &DAT_142c4df38;
}
}   // namespace f4m_142b6bfb0
