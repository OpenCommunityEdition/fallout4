#include "f4_common.h"
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include <stdlib.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x14006e5e0
// EffectSetting::EffectSetting   effectsetting.cpp:198
namespace f4m_14006e5e0 {
// src: PC_PDB_2019 0x14006e5e0
struct TESForm {
    TESForm();
    virtual void Unknown();
    uint8_t reserved[0x1a - 8];
    uint8_t formType;
    uint8_t reserved2[0x20 - 0x1b];
};

struct BGSLocalizedString {
    BGSLocalizedString();
    void* data;
};

struct TESFullName {
    virtual void Unknown();
    BGSLocalizedString name;
};

struct BGSMenuDisplayObject {
    BGSMenuDisplayObject();
    virtual void Unknown();
    uint8_t reserved[8];
};

struct BaseFormComponent {
    virtual void Unknown();
};

struct IKeywordFormBase {
    virtual void Unknown();
};

struct BGSKeywordForm : BaseFormComponent, IKeywordFormBase {
    BGSKeywordForm();
    uint8_t reserved[16];
};

struct TESCondition {
    TESCondition();
    uint64_t reserved;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // 0x141b10fd0
void BSTArrayBase_ctor(BSTArrayBase* base);               // 0x141b10d00

class EffectSetting;
struct EffectSetting_CounterEffects : BSSimpleList<EffectSetting*> {
    EffectSetting_CounterEffects() { this->m_item = nullptr; this->m_pkNext = nullptr; }
};

struct EffectSetting_SoundPairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    EffectSetting_SoundPairArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm {
public:
    struct EffectSettingData {
        EffectSettingData();
        uint8_t reserved[0x100];
    };

    EffectSetting();

    virtual void Unknown();

    void* pFilterValidationFunction;
    void* pFilterValidationItem;
    EffectSettingData data;
    EffectSetting_CounterEffects counterEffects;
    EffectSetting_SoundPairArray EffectSounds;
    BGSLocalizedString strMagicItemDescription;
    int iEffectLoadedCount;
    int iAssociatedItemLoadedCount;
    TESCondition Conditions;
};

// src: PC_PDB_2019 0x14006e5e0
EffectSetting::EffectSetting()
    : pFilterValidationFunction(nullptr),
      pFilterValidationItem(nullptr),
      iEffectLoadedCount(0),
      iAssociatedItemLoadedCount(0) {
    formType = 0x15;
}
}   // namespace f4m_14006e5e0

// @f4 0x14006e6d0
// EffectSetting::~EffectSetting   effectsetting.cpp:207
namespace f4m_14006e6d0 {
// EffectSetting::~EffectSetting  // src: PDB 1.10.155

extern const unsigned char DAT_142c4bf38[];
extern const unsigned char DAT_142c4e328[];
extern const unsigned char DAT_142c4e588[];
extern const unsigned char DAT_142c4e5d8[];
extern const unsigned char DAT_142c4e628[];
extern const unsigned char DAT_142c4e670[];

extern "C" {
void BSSimpleList_dtor(void*);   // BSSimpleList<EffectSetting*>::~BSSimpleList
void BGSKeywordForm_dtor(void*);   // BGSKeywordForm::~BGSKeywordForm
void BGSMenuDisplayObject_dtor(void*);   // BGSMenuDisplayObject::~BGSMenuDisplayObject
void TESForm_dtor(void*);   // TESForm::~TESForm
void TESCondition_dtor(void*);   // TESCondition::~TESCondition
void TESCondition_ClearAllConditionItems(void*);   // TESCondition::ClearAllConditionItems
void BSTArrayBase_dtor(void*);   // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_Deallocate(void*);   // BSTArrayHeapAllocator::Deallocate
void BSTArrayHeapAllocator_dtor(void*);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BSFixedStringCS_dtor(void*);   // BSFixedStringCS::~BSFixedStringCS
}

struct TESCondition {
    char data[8];
};

struct SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct EffectSetting {
    const unsigned char* TESForm_vftable;      // 0x00
    char pad08[0x18];                          // 0x08
    const unsigned char* TESFullName_vftable;  // 0x20
    void* strFullName;                         // 0x28
    const unsigned char* MenuDisplay_vftable;  // 0x30
    char pad38[8];                             // 0x38
    const unsigned char* KeywordForm_vftable;  // 0x40
    const unsigned char* KeywordForm_vftable2; // 0x48
    char pad50[0x120];                         // 0x50
    char counterEffects[0x10];                 // 0x170
    SoundPairArray EffectSounds;               // 0x180
    void* strMagicItemDescription;             // 0x198
    char pad1a0[8];                            // 0x1a0
    TESCondition Conditions;                   // 0x1a8

    void Destroy(int bDelete);  // EffectSetting::~EffectSetting  // src: PDB 1.10.155
};

void EffectSetting::Destroy(int bDelete)
{
    (void)bDelete;
    EffectSetting* pObj = this;

    pObj->TESForm_vftable = DAT_142c4e328;
    pObj->TESFullName_vftable = DAT_142c4e588;
    pObj->MenuDisplay_vftable = DAT_142c4e5d8;
    pObj->KeywordForm_vftable = DAT_142c4e628;
    pObj->KeywordForm_vftable2 = DAT_142c4e670;

    SoundPairArray* sounds = &pObj->EffectSounds;
    if (sounds->data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(sounds);
        sounds->size = 0;
    }

    TESCondition_ClearAllConditionItems(&pObj->Conditions);
    TESCondition_dtor(&pObj->Conditions);
    BSFixedStringCS_dtor(&pObj->strMagicItemDescription);

    if (sounds->data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(sounds);
        sounds->size = 0;
    }
    BSTArrayBase_dtor(static_cast<BSTArrayBase*>(sounds));
    BSTArrayHeapAllocator_dtor(sounds);

    BSSimpleList_dtor(&pObj->counterEffects[0]);
    BGSKeywordForm_dtor(&pObj->KeywordForm_vftable);
    BGSMenuDisplayObject_dtor(&pObj->MenuDisplay_vftable);
    BSFixedStringCS_dtor(&pObj->strFullName);

    pObj->TESFullName_vftable = DAT_142c4bf38;
    TESForm_dtor(pObj);
}
}   // namespace f4m_14006e6d0

// @f4 0x14006e7f0
// EffectSetting::Load   effectsetting.cpp:321
namespace f4m_14006e7f0 {
// src: RTTI (EffectSetting, vtable slot 9). Loads a magic effect record from
// the plugin file: reads every chunk, converts old actor value indexes,
// collects counter effects and the effect's sounds.

class TESFile
{
public:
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

class ScrapHeap;
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
    void* Allocate(uint64_t size, uint32_t align, bool aligned);
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void  MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);
void* ScrapHeap_Allocate(ScrapHeap* heap, uint64_t size, uint32_t align);
void  ScrapHeap_Deallocate(ScrapHeap* heap, void* memory);


class TESForm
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

    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    void TESForm_LoadVMData(TESFile* file);
    void TESForm_LoadSoundTagComponent(TESFile* file);
    void TESForm_LoadForm(TESFile* file);
    void TESForm_SetKnownFlag(uint32_t value);

    uint64_t unk08;
    uint32_t flags;              // +0x10
    uint32_t formID;             // +0x14
    uint64_t unk18;
};

class TESFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class EffectSetting;

struct CounterEffectNode
{
    EffectSetting* item;
    CounterEffectNode* next;
};

struct SoundPair
{
    uint32_t type;
    uint32_t pad04;
    void* sound;                 // +0x08
};

struct SoundArray
{
    SoundPair* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;               // +0x10
    uint32_t pad14;
};

struct KeywordPart
{
    void BGSKeywordForm_Load(TESFile* file);
    uint64_t unk00[6];
};

struct EffectSettingData
{
    uint8_t  unk00[0x20];
    uint16_t counterEffectCount; // +0x20
    uint8_t  unk22[0xde];
};

struct FileDataHeader
{
    uint64_t value;
};

struct EffectSettingFileData
{
    FileDataHeader header;
    uint32_t unk08;
    uint32_t secondaryValue;     // +0x0c
    uint32_t primaryValue;       // +0x10
    uint8_t  unk14[0x30];
    uint32_t resistValue;        // +0x44
    uint8_t  unk48[0x10];
    uint32_t skillValue;         // +0x58
    uint8_t  unk5c[0x3c];
};

class EffectSetting : public TESForm, public TESFullName
{
public:
    bool EffectSetting_Load(TESFile* file);

    uint64_t unk30;
    uint64_t debrisValue;        // +0x38
    KeywordPart keywords;        // +0x40
    EffectSettingData data;      // +0x70
    CounterEffectNode counterEffects;  // +0x170
    SoundArray sounds;           // +0x180
    uint64_t description[2];     // +0x198
    uint64_t conditions[2];      // +0x1a8
};

int32_t  TESFile_GetTESForm(TESFile* file);
int32_t  TESFile_GetTESChunk(TESFile* file);
bool     TESFile_NextChunk(TESFile* file);
bool     TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void     MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void     MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void     Template_Items_Load(void* objectTemplate, TESFile* file);
void     TESFullName_LoadFullNameChunk(TESFullName* fullName, TESFile* file);
void     BGSLocalizedString_LoadChunk(void* description, TESFile* file);
void     TESCondition_Load(void* conditions, TESFile* file);
TESForm* ActorValue_RemapActorValueIndex(uint32_t index);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void     EffectSettingDataSaveStruct_CopyTo(EffectSettingFileData* source, EffectSettingData* dest);
void     TESFile_GetChunkDataStructArrayStream(TESFile* file, SoundPair* pairs, uint32_t count);
void     BSTArray_Add(SoundArray* sounds, SoundPair* pair);

static inline uint32_t ValueFormID(uint32_t index)
{
    TESForm* form = ActorValue_RemapActorValueIndex(index);
    if (form)
        return form->formID;
    return 0;
}

bool EffectSetting::EffectSetting_Load(TESFile* file)
{
    if (TESFile_GetTESForm(file) != 0x15)
        return false;
    TESForm_LoadForm(file);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        switch (chunk) {
        case 'DAMV':
            TESForm_LoadVMData(file);
            break;
        case 'BODM':
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                debrisValue = value;
            }
            break;
        case 'ATAD':
            {
                EffectSettingFileData fileData;
                fileData.header = FileDataHeader();
                TESFile_GetChunkData(file, &fileData, sizeof(fileData));
                memset(&data, 0, sizeof(data));
                if (file->version < 0x4e) {
                    fileData.resistValue = ValueFormID(fileData.resistValue);
                    fileData.skillValue = ValueFormID(fileData.skillValue);
                    fileData.primaryValue = ValueFormID(fileData.primaryValue);
                    fileData.secondaryValue = ValueFormID(fileData.secondaryValue);
                }
                EffectSettingDataSaveStruct_CopyTo(&fileData, &data);
                TESForm_SetKnownFlag(0);
            }
            break;
        case 'ADTC':
            TESCondition_Load(conditions, file);
            break;
        case 'DDNS':
            {
                uint32_t count = file->chunkSize >> 3;
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                SoundPair* pairs = (SoundPair*)ScrapHeap_Allocate(DAT_1438cc980.GetThreadScrapHeap(), uint64_t(count) << 4, 8);
                TESFile_GetChunkDataStructArrayStream(file, pairs, count);
                for (uint32_t i = 0; i < count; ++i) {
                    uint32_t size = sounds.size;
                    void* found = 0;
                    uint32_t j = 0;
                    while (!found) {
                        if (j >= size)
                            break;
                        if (sounds.data[j].type == pairs[i].type)
                            found = sounds.data[j].sound;
                        ++j;
                    }
                    if (!found)
                        BSTArray_Add(&sounds, &pairs[i]);
                }
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                ScrapHeap_Deallocate(DAT_1438cc980.GetThreadScrapHeap(), pairs);
            }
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
        case 'ECSE':
            {
                uint32_t formID;
                TESFile_GetChunkData(file, &formID, 4);
                TESForm::AddCompileIndex(formID, file);
                EffectSetting* effect = dynamic_cast<EffectSetting*>(TESForm_GetFormByNumericID(formID));
                if (effect) {
                    CounterEffectNode* list = &counterEffects;
                    if (list->item) {
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        CounterEffectNode* node = (CounterEffectNode*)DAT_1438cc980.Allocate(sizeof(CounterEffectNode), 0, false);
                        if (node) {
                            EffectSetting* first = list->item;
                            node->next = 0;
                            node->item = first;
                        } else {
                            node = 0;
                        }
                        node->next = list->next;
                        list->next = node;
                        list->item = effect;
                    } else {
                        list->item = effect;
                    }
                    uint32_t total = 0;
                    for (CounterEffectNode* n = &counterEffects; n; n = n->next) {
                        if (n->item)
                            ++total;
                    }
                    data.counterEffectCount = (uint16_t)total;
                }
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
        case 'MAND':
            BGSLocalizedString_LoadChunk(description, file);
            break;
        case 'LLUF':
            TESFullName_LoadFullNameChunk(static_cast<TESFullName*>(this), file);
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'PCTS':
            TESForm_LoadSoundTagComponent(file);
            break;
        case 'ZISK':
            keywords.BGSKeywordForm_Load(file);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace f4m_14006e7f0

// @f4 0x14006ed90
// EffectSetting::InitItemImpl   effectsetting.cpp:462
namespace f4m_14006ed90 {
struct PluginFile;
struct SoundDescriptor;

class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t flags;
    bool IsDeleted() const { return ((flags >> 3) & 1) != 0; }
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t formType;
};

class TESObjectLIGH : public TESForm {};
class TESEffectShader : public TESForm {};
class BGSExplosion : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSImpactDataSet : public TESForm {};
class BGSDualCastData : public TESForm {};
class BGSReferenceEffect : public TESForm {};
class SpellItem : public TESForm {};
class BGSPerk : public TESForm {};
class TESImageSpaceModifier : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSProjectile : public TESForm {
public:
    char projectileData[0xa0];
    uint32_t projectileFlags;
};

PluginFile* TESForm_GetFile(TESForm* form, int index);
void TESForm_AddCompileIndex(uint32_t* id, PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t id);
SoundDescriptor* BGSAudio_GetSoundDescriptor(uint32_t id);

template <class T>
union FormLink
{
    uint32_t id;
    T* form;

    void Resolve(TESForm* owner, uint32_t& formId)
    {
        formId = id;
        if (formId)
        {
            TESForm_AddCompileIndex(&formId, TESForm_GetFile(owner, -1));
            form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formId));
        }
    }

    void Resolve(TESForm* owner)
    {
        uint32_t formId;
        Resolve(owner, formId);
    }
};

bool EffectArchetypes_IsFlagSet(uint32_t archetype, uint32_t attribute);
ActorValueInfo* EffectArchetypes_GetFixedActorValue(uint32_t archetype);
struct Conditions;
void TESCondition_InitItem(Conditions*, TESForm* owner);
void TESForm_SetInitialized(TESForm* form, bool linked);

struct EffectSound {
    uint32_t stage;
    FormLink<SoundDescriptor> descriptor;
};

struct SoundList {
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
    EffectSound& operator[](uint32_t index) {
        return static_cast<EffectSound*>(storage.data)[index];
    }
    void Remove(uint32_t index) {
        if (base.size == 1) {
            if (storage.data) base.size = 0;
        } else {
            base.MoveItems(storage.data, index, index + 1, base.size - index - 1, sizeof(EffectSound));
            --base.size;
        }
    }
};

struct Conditions { void* head; };

class EffectSetting : public TESForm {
public:
    char formComponents[0x50];
    uint32_t effectFlags;
    float baseCost;
    FormLink<TESForm> associatedForm;
    FormLink<ActorValueInfo> magicSkill;
    FormLink<ActorValueInfo> resistance;
    uint64_t costSettings;
    FormLink<TESObjectLIGH> light;
    uint64_t taperSettings;
    FormLink<TESEffectShader> hitShader, enchantShader;
    char castingSettings[0x18];
    uint32_t archetype;
    uint32_t castingFlags;
    FormLink<ActorValueInfo> primaryValue;
    FormLink<BGSProjectile> projectile;
    FormLink<BGSExplosion> explosion;
    uint64_t deliverySettings;
    FormLink<ActorValueInfo> secondaryValue;
    FormLink<BGSArtObject> castingArt, hitArt;
    FormLink<BGSImpactDataSet> impactSet;
    uint64_t skillSettings;
    FormLink<BGSDualCastData> dualCast;
    uint64_t dualCastSettings;
    FormLink<BGSArtObject> enchantArt;
    FormLink<BGSReferenceEffect> hitReferenceEffect, enchantReferenceEffect;
    FormLink<SpellItem> equipAbility;
    FormLink<TESImageSpaceModifier> imageSpace;
    FormLink<BGSPerk> perk;
    char effectParameters[0x20];
    SoundList sounds;
    char effectDescription[0x10];
    Conditions conditions;
};

void EffectSetting_InitItemImpl(EffectSetting* effect) {
    if (effect->IsDeleted())
        return;

    uint32_t id = effect->associatedForm.id;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(effect, -1));
        effect->associatedForm.form = TESForm_GetFormByNumericID(id);
    }
    effect->light.Resolve(effect, id);
    effect->hitShader.Resolve(effect, id);
    effect->enchantShader.Resolve(effect, id);
    effect->projectile.Resolve(effect, id);
    if (effect->projectile.form && (effect->projectile.form->projectileFlags & 0x200000))
        effect->effectFlags |= 0x2000000;
    else
        effect->effectFlags &= ~0x2000000;
    effect->explosion.Resolve(effect, id);
    effect->castingArt.Resolve(effect, id);
    effect->hitArt.Resolve(effect, id);
    effect->enchantArt.Resolve(effect, id);

    for (uint32_t i = 0; i < effect->sounds.base.size; ++i) {
        EffectSound& sound = effect->sounds[i];
        id = sound.descriptor.id;
        if (id) {
            TESForm_AddCompileIndex(&id, TESForm_GetFile(effect, -1));
            sound.descriptor.form = BGSAudio_GetSoundDescriptor(id);
            if (!sound.descriptor.form) {
                effect->sounds.Remove(i);
                --i;
            }
        }
    }

    effect->impactSet.Resolve(effect, id);
    effect->dualCast.Resolve(effect, id);
    effect->hitReferenceEffect.Resolve(effect, id);
    effect->enchantReferenceEffect.Resolve(effect, id);
    effect->equipAbility.Resolve(effect, id);
    effect->perk.Resolve(effect, id);
    effect->imageSpace.Resolve(effect, id);
    effect->primaryValue.Resolve(effect, id);
    effect->secondaryValue.Resolve(effect, id);
    effect->resistance.Resolve(effect, id);
    effect->magicSkill.Resolve(effect, id);

    if (EffectArchetypes_IsFlagSet(effect->archetype, 2) && !effect->primaryValue.form)
        effect->primaryValue.form = EffectArchetypes_GetFixedActorValue(effect->archetype);
    if (effect->archetype == 0x11)
        effect->effectFlags |= 0x40000;
    else
        effect->effectFlags &= ~0x40000;
    TESCondition_InitItem(&effect->conditions, effect);
    TESForm_SetInitialized(effect, true);
}
}   // namespace f4m_14006ed90

// @f4 0x14006f530
// EffectSetting::Copy   effectsetting.cpp:235
namespace f4m_14006f530 {
// Public layout reference: CommonLibF4 EffectSetting and TESForm.
class TESForm {
public:
    virtual ~TESForm();
    virtual void ReservedSlot01();
    virtual void ReservedSlot02();
    virtual void ReservedSlot03();
    virtual void ReservedSlot04();
    virtual void ReservedSlot05();
    virtual void ReservedSlot06();
    virtual void ReservedSlot07();
    virtual void ReservedSlot08();
    virtual void ReservedSlot09();
    virtual void ReservedSlot0A();
    virtual void ReservedSlot0B();
    virtual void ReservedSlot0C();
    virtual void ReservedSlot0D();
    virtual void ReservedSlot0E();
    virtual void ReservedSlot0F();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot1A();
    virtual void ReservedSlot1B();
    virtual void ReservedSlot1C();
    virtual void ReservedSlot1D();
    virtual void ReservedSlot1E();
    virtual void ReservedSlot1F();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot2A();
    virtual void ReservedSlot2B();
    virtual void ReservedSlot2C();
    virtual void ReservedSlot2D();
    virtual void ReservedSlot2E();
    virtual void ReservedSlot2F();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot3A();
    virtual void ReservedSlot3B();
    virtual void ReservedSlot3C();
    virtual void ReservedSlot3D();
    virtual void ReservedSlot3E();
    virtual void ReservedSlot3F();
    virtual void ReservedSlot40();

    virtual void SetFormID(uint32_t id, bool updateFile);
    uint64_t sourceFiles;
    uint32_t formFlags;
    bool IsTemporary() const { return ((formFlags >> 14) & 1) != 0; }
    uint32_t formID;
    unsigned char formState[8];
};
class ActorValueInfo;
class ActorValueInfo;
class TESObjectLIGH;
class TESEffectShader;
class TESEffectShader;
class ActorValueInfo;
class BGSProjectile;
class BGSExplosion;
class ActorValueInfo;
class BGSArtObject;
class BGSArtObject;
class BGSImpactDataSet;
class BGSDualCastData;
class BGSArtObject;
class BGSReferenceEffect;
class BGSReferenceEffect;
class SpellItem;
class TESImageSpaceModifier;
class BGSPerk;

struct EffectSettingData {
    uint32_t flags;
    float baseCost;
    TESForm* associatedForm;
    ActorValueInfo* associatedSkill;
    ActorValueInfo* resistVariable;
    int16_t numCounterEffects;
    TESObjectLIGH* light;
    float taperWeight;
    TESEffectShader* effectShader;
    TESEffectShader* enchantEffect;
    int32_t minimumSkill;
    int32_t spellmakingArea;
    float spellmakingChargeTime;
    float taperCurve;
    float taperDuration;
    float secondaryAVWeight;
    uint32_t archetype;
    ActorValueInfo* primaryAV;
    BGSProjectile* projectileBase;
    BGSExplosion* explosion;
    uint32_t castingType;
    uint32_t delivery;
    ActorValueInfo* secondaryAV;
    BGSArtObject* castingArt;
    BGSArtObject* hitEffectArt;
    BGSImpactDataSet* impactDataSet;
    float skillUsageMult;
    BGSDualCastData* dualCastData;
    float dualCastScale;
    BGSArtObject* enchantEffectArt;
    BGSReferenceEffect* hitVisuals;
    BGSReferenceEffect* enchantVisuals;
    SpellItem* equipAbility;
    TESImageSpaceModifier* imageSpaceMod;
    BGSPerk* perk;
    int32_t castingSoundLevel;
    float aiScore;
    float aiDelayTime;

};
struct CounterEffects {
    const void* first;
    const void* next;
};
struct BGSLocalizedString {
    const char* text;
    void BSFixedStringCS_op_assign(const BGSLocalizedString&) throw();
};
struct TESCondition {
    void* head;
    void TESCondition_Copy(const TESCondition&, void*) throw();
};
class EffectSetting : public TESForm {
public:
    void Copy(TESForm* form);
    unsigned char components[0x50];
    EffectSettingData data;
    CounterEffects counterEffects;
    unsigned char effectSounds[0x18];
    BGSLocalizedString description;
    uint32_t effectLoadedCount;
    uint32_t associatedItemLoadedCount;
    TESCondition conditions;
};
struct TESDataHandler;
extern TESDataHandler* DAT_1458cf080;
void TESForm_CopyAllComponents(TESForm*, TESForm*) throw();
void EffectArchetypes_GetEffectSettingFlags(uint32_t archetype, uint32_t* flags, uint32_t* settings) throw();
void EffectSetting_SetCounterEffects(EffectSetting*, const CounterEffects&) throw();
uint32_t TESDataHandler_GetNextID(TESDataHandler*) throw();

static_assert(sizeof(EffectSettingData) == 0x100, "Effect setting data layout");
static_assert(sizeof(EffectSetting) == 0x1b0, "Effect setting layout");

// src: CommonLibF4 EffectSetting and TESForm copy interface.
void EffectSetting::Copy(TESForm* form)
{
    const auto* source = dynamic_cast<EffectSetting*>(form);
    if (!source)
        return;

    TESForm_CopyAllComponents(this, form);
    auto& target = data;
    const auto& from = source->data;
    const uint32_t noDurationOrMagnitude = (1u << 9) | (1u << 10);

    target.flags = from.flags;
    target.baseCost = from.baseCost;

    const float secondaryWeight = from.secondaryAV ? from.secondaryAVWeight : 0.0f;
    target.secondaryAVWeight = target.secondaryAV ? secondaryWeight : 0.0f;

    const uint32_t archetype = from.archetype;
    uint32_t archetypeFlags = 0;
    uint32_t archetypeSettings = 0;
    target.archetype = archetype;
    EffectArchetypes_GetEffectSettingFlags(archetype, &archetypeFlags, &archetypeSettings);
    if (archetypeFlags)
        target.flags |= archetypeFlags;

    target.castingType = from.castingType;
    target.delivery = from.delivery;
    const float taperDuration = !(from.flags & noDurationOrMagnitude) ? from.taperDuration : 0.0f;
    if (!(target.flags & noDurationOrMagnitude) && taperDuration >= 0.0f)
        target.taperDuration = taperDuration;

    const float taperWeight = !(from.flags & noDurationOrMagnitude) ? from.taperWeight : 0.0f;
    if (!(target.flags & noDurationOrMagnitude))
        target.taperWeight = taperWeight;

    const float taperCurve = !(from.flags & noDurationOrMagnitude) ? from.taperCurve : 0.0f;
    if (!(target.flags & noDurationOrMagnitude))
        target.taperCurve = taperCurve;

    target.minimumSkill = from.minimumSkill;
    target.spellmakingArea = from.spellmakingArea;
    target.spellmakingChargeTime = from.spellmakingChargeTime;
    target.dualCastScale = from.dualCastScale;
    target.skillUsageMult = from.skillUsageMult;
    target.castingSoundLevel = from.castingSoundLevel;
    target.aiScore = from.aiScore;
    target.aiDelayTime = from.aiDelayTime;
    target.primaryAV = from.primaryAV;
    target.secondaryAV = from.secondaryAV;
    target.resistVariable = from.resistVariable;
    target.associatedSkill = from.associatedSkill;
    target.associatedForm = from.associatedForm;
    target.light = from.light;
    target.effectShader = from.effectShader;
    target.enchantEffect = from.enchantEffect;
    target.projectileBase = from.projectileBase;
    target.explosion = from.explosion;
    target.castingArt = from.castingArt;
    target.hitEffectArt = from.hitEffectArt;
    target.impactDataSet = from.impactDataSet;
    target.dualCastData = from.dualCastData;
    target.enchantEffectArt = from.enchantEffectArt;
    target.hitVisuals = from.hitVisuals;
    target.enchantVisuals = from.enchantVisuals;
    target.equipAbility = from.equipAbility;
    target.perk = from.perk;
    target.imageSpaceMod = from.imageSpaceMod;

    EffectSetting_SetCounterEffects(this, source->counterEffects);
    description.BSFixedStringCS_op_assign(source->description);
    conditions.TESCondition_Copy(source->conditions, nullptr);

    if (!IsTemporary() && formID == 0)
        SetFormID(TESDataHandler_GetNextID(DAT_1458cf080), true);
}
}   // namespace f4m_14006f530

// @f4 0x14006f870
// EffectSetting::ClearData   effectsetting.cpp:571
namespace f4m_14006f870 {
// Clears a magic effect form's data: frees its effect sounds, then clears its conditions.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// A BSTArray's layout over the shared headers: its heap block, then its element count.
struct SoundPairArray
{
    // Frees the heap block and empties the array.
    void FreeBlock()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESCondition
{
public:
    void TESCondition_ClearAllConditionItems();

    void* head;                          // src: CommonLibF4 TESCondition.h
};

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    void EffectSetting_ClearData();

    unsigned char unknown000[0x180];
    SoundPairArray effectSounds;
    unsigned char unknown198[0x10];
    TESCondition conditions;
};

void EffectSetting::EffectSetting_ClearData()
{
    effectSounds.FreeBlock();
    conditions.TESCondition_ClearAllConditionItems();
}
}   // namespace f4m_14006f870

// @f4 0x14006f8c0
// EffectSetting::ShouldNegateMagnitude   effectsetting.cpp:1023
namespace f4m_14006f8c0 {
class ActorValueInfo
{
public:
    enum { kDamageIncreasesValue = 1u << 26 };

    unsigned char precedingData[0x16C];
    uint32_t flags;
};

class EffectSetting
{
public:
    enum { kDetrimental = 1u << 2 };

    unsigned char precedingData[0x70];
    uint32_t flags;

    bool ShouldNegateMagnitude(const ActorValueInfo& actorValue);
};

// src: PC_PDB_2019 0x14006f8c0
bool EffectSetting::ShouldNegateMagnitude(const ActorValueInfo& actorValue)
{
    const bool detrimental = (flags & kDetrimental) != 0;
    const bool damageIncreasesValue = (actorValue.flags & ActorValueInfo::kDamageIncreasesValue) != 0;
    return (detrimental && !damageIncreasesValue) || (!detrimental && damageIncreasesValue);
}
}   // namespace f4m_14006f8c0

// @f4 0x14006f8f0
// EffectSetting::SetEffectName   effectsetting.cpp:580
namespace f4m_14006f8f0 {
struct EffectSetting;

struct EffectSetting
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

extern __declspec(thread) int etMemContextS;
void BGSLocalizedString_SetString(void*, void*);
unsigned char BGSLocalizedString_GetEquals(void*, void*);

void EffectSetting_SetEffectName(EffectSetting* apThis, void* apEffectName)
{
    if (BGSLocalizedString_GetEquals(&apThis->m28, apEffectName) == 0)
    {
        int value = etMemContextS;
        etMemContextS = 0x62;
        BGSLocalizedString_SetString(&apThis->m28, apEffectName);
        etMemContextS = value;
    }
}
}   // namespace f4m_14006f8f0

// @f4 0x14006f970
// EffectSetting::SetCounterEffects   effectsetting.cpp:593
namespace f4m_14006f970 {
// EffectSetting::SetCounterEffects  // src: PDB 1.10.155
struct BSSimpleList {
    void* m_item;
    BSSimpleList* m_pkNext;
};

struct EffectSetting {
    char pad0[0x90];
    volatile unsigned short iNumCounterEffects;
    char pad1[0xDE];
    BSSimpleList counterEffects;

    void EffectSetting_SetCounterEffects(const BSSimpleList* arCounterEffects);
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSSimpleList_RemoveAll(void*, void*, void*);
void* MemoryManager_Allocate(void*, unsigned int, void*, bool);
void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, void*);

void EffectSetting::EffectSetting_SetCounterEffects(const BSSimpleList* arCounterEffects)
{
    BSSimpleList* node;
    BSSimpleList* next;
    void* item;
    void* mem;
    BSSimpleList* newNode;
    const BSSimpleList* list = arCounterEffects;

    if (counterEffects.m_pkNext != nullptr) {
        do {
            next = counterEffects.m_pkNext->m_pkNext;
            counterEffects.m_pkNext->m_pkNext = nullptr;
            node = counterEffects.m_pkNext;
            if (node != nullptr) {
                BSSimpleList_RemoveAll(node, nullptr, nullptr);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, node, false);
            }
            counterEffects.m_pkNext = next;
        } while (next != nullptr);
    }

    counterEffects.m_item = nullptr;
    iNumCounterEffects = 0;

    for (; list != nullptr; list = list->m_pkNext) {
        item = list->m_item;
        if (item == nullptr)
            break;
        if (counterEffects.m_item != nullptr) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            mem = MemoryManager_Allocate(&DAT_1438cc980, 16, nullptr, false);
            if (mem != nullptr) {
                void* oldTail = counterEffects.m_item;
                newNode = (BSSimpleList*)mem;
                newNode->m_pkNext = nullptr;
                newNode->m_item = oldTail;
            } else {
                newNode = nullptr;
            }
            newNode->m_pkNext = counterEffects.m_pkNext;
            counterEffects.m_pkNext = newNode;
        }
        counterEffects.m_item = item;
        ++iNumCounterEffects;
    }
}
}   // namespace f4m_14006f970

// @f4 0x14006fad0
// EffectSetting::GetResistanceVariable   effectsetting.cpp:988
namespace f4m_14006fad0 {
struct Other {
    char pad[0x20];
    void* field20;
};

struct Self {
    char pad[0x78];
    Other* ptr78;
    char pad2[8];
    void* field88;
    char pad3[0x40];
    int fieldD0;
};

void* EffectSetting_GetResistanceVariable(Self* self)
{
    if (self->fieldD0 == 0x2d) {
        Other* o = self->ptr78;
        if (o)
            return o->field20;
        return 0;
    }
    return self->field88;
}
}   // namespace f4m_14006fad0

// @f4 0x14006fb00
// EffectSetting::CreateFilter   effectsetting.cpp:619
namespace f4m_14006fb00 {
// src: PC_PDB_2019 0x14006fb00 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* EffectSetting_ctor(uint8_t*);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* EffectSetting_CreateFilter()
{
    uint8_t* v0;
    uint8_t* r0;
    uint8_t* r1;
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
    }
    r0 = MemoryManager_Allocate(DAT_1438cc980, (uint64_t)0x1b0, 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        r1 = EffectSetting_ctor(r0);
        v0 = r1;
    } else {
        v0 = 0;
    }
    *(uint32_t*)(v0 + 0x70) = 0;
    *(uint64_t*)(v0 + 0x80) = (uint64_t)0;
    return v0;
}
}   // namespace f4m_14006fb00

// @f4 0x14006fb70
// EffectSetting::FilterCompare   effectsetting.cpp:636
namespace f4m_14006fb70 {
struct EffectSetting;

struct EffectForm
{
    const void* methods;
    const void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct EffectName
{
    const void* methods;
    const char* text;
};

struct EffectMenuDisplay
{
    const void* methods;
    const void* displayObject;
};

struct EffectKeywords
{
    const void* methods;
    const void* keywordInterface;
    const void* keywords;
    uint32_t count;
};

struct EffectProperties
{
    uint32_t flags;
    float baseCost;
    const void* associatedForm;
    const void* associatedSkill;
    const void* resistance;
    uint16_t counterEffectCount;
    const void* light;
    float taperWeight;
    const void* effectShader;
    const void* enchantmentShader;
    int32_t minimumSkill;
    int32_t craftingArea;
    float craftingChargeTime;
    float taperCurve;
    float taperDuration;
    float secondaryValueWeight;
    int32_t archetype;
    const void* primaryActorValue;
    const void* projectile;
    const void* explosion;
    int32_t castingType;
    int32_t delivery;
};

struct EffectSetting
{
    EffectForm form;
    EffectName name;
    EffectMenuDisplay menu;
    EffectKeywords keywords;
    bool (*validateFilter)(EffectSetting* candidate, void* context);
    void* filterContext;
    EffectProperties properties;
};

// EffectSetting::FilterCompare (this = the candidate); the low byte of the 0/1 result is returned.
// src: PC_PDB_2019 0x14006fb70
uint8_t EffectSetting_FilterCompare(EffectSetting* candidate, const EffectSetting* filter,
                   bool matchAnyFlag, uint32_t excludedFlags)
{
    if (!filter)
        return true;

    uint32_t accepted = 0;
    if (!filter->validateFilter || filter->validateFilter(candidate, filter->filterContext))
    {
        const uint32_t requiredFlags = filter->properties.flags;
        bool flagsMatch = true;
        if (requiredFlags)
        {
            if (matchAnyFlag)
                flagsMatch = (candidate->properties.flags & requiredFlags) != 0;
            else
                flagsMatch = (candidate->properties.flags & requiredFlags) == requiredFlags;
        }

        if (flagsMatch)
        {
            uint32_t passesExclusion = 1;
            if (excludedFlags)
                passesExclusion = (candidate->properties.flags & excludedFlags) != excludedFlags;

            if (passesExclusion)
                accepted = candidate->properties.associatedSkill == filter->properties.associatedSkill &&
                    candidate->properties.castingType == filter->properties.castingType &&
                    candidate->properties.delivery == filter->properties.delivery;
        }
    }
    return static_cast<uint8_t>(accepted);
}
}   // namespace f4m_14006fb70

// @f4 0x14006fc80
// EffectSetting::SetEffectArchetype   effectsetting.cpp:1007
namespace f4m_14006fc80 {
extern "C" void EffectArchetypes_GetEffectSettingFlags(uint32_t value, uint32_t* flags, uint32_t* secondaryFlags);

// src: reasoned name
void SetValueAndApplyFlags(void* object, uint32_t value)
{
    uint8_t* bytes = static_cast<uint8_t*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0xd0) = value;

    uint32_t flags = 0;
    uint32_t secondaryFlags = 0;
    EffectArchetypes_GetEffectSettingFlags(value, &flags, &secondaryFlags);

    if (flags != 0) {
        *reinterpret_cast<uint32_t*>(bytes + 0x70) |= flags;
    }
}
}   // namespace f4m_14006fc80

// @f4 0x14006fcd0
// EffectSetting::GetObjectTypeName   effectsetting.cpp:782
namespace f4m_14006fcd0 {
extern const char* EffectArchetypes_GetArchetypeName(int32_t archetype);

const char* EffectSetting_GetObjectTypeName(const void* effectSetting)
{
    const char* record = static_cast<const char*>(effectSetting);
    const int32_t archetype = *reinterpret_cast<const int32_t*>(record + 0xD0);
    return EffectArchetypes_GetArchetypeName(archetype);
}
}   // namespace f4m_14006fcd0

// @f4 0x14006fcf0
// EffectSetting::GetImpactData   effectsetting.cpp:859
namespace f4m_14006fcf0 {
extern "C" void* BGSImpactDataSet_GetImpactData(void* a, unsigned int b);

struct Other {
    char pad[0x88];
    void* field88;
};

struct Self {
    char pad[0x110];
    void* field110;
    char pad2[8];
    Other* ptr120;
};

void* EffectSetting_GetImpactData(Self* self, bool useAlt, unsigned int c)
{
    void* result = self->field110;
    if (useAlt) {
        Other* o = self->ptr120;
        if (o) {
            void* alt = o->field88;
            if (alt)
                result = alt;
        }
    }
    if (result)
        return BGSImpactDataSet_GetImpactData(result, c);
    return 0;
}
}   // namespace f4m_14006fcf0

// @f4 0x14006fd30
// EffectSetting::GetAssociatedKeyword   effectsetting.cpp:788
namespace f4m_14006fd30 {
struct Other {
    char pad[0x1a];
    unsigned char byte1A;
};

struct Self {
    char pad[0x78];
    Other* ptr78;
};

void* EffectSetting_GetAssociatedKeyword(Self* self)
{
    Other* o = self->ptr78;
    if (o && o->byte1A == 4)
        return o;
    return 0;
}
}   // namespace f4m_14006fd30

// @f4 0x14006fd50
// EffectSetting::HasKeyword   effectsetting.cpp:799
namespace f4m_14006fd50 {
struct PluginFileList;
struct KeywordQueryContext;

struct Form
{
    void** dispatch;
    PluginFileList* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct EffectSetting
{
    const Form* GetAssociatedForm() const
    {
        const size_t associatedFormOffset = 0x30;
        return *reinterpret_cast<const Form* const*>(reinterpret_cast<const char*>(this) + associatedFormOffset);
    }

    int32_t GetArchetype() const
    {
        const size_t archetypeOffset = 0x88;
        return *reinterpret_cast<const int32_t*>(reinterpret_cast<const char*>(this) + archetypeOffset);
    }

    bool EffectSetting_HasKeyword(const Form* keyword, const KeywordQueryContext* context) const;
};

bool BGSKeywordForm_HasKeyword(const EffectSetting* effect, const Form* keyword, const KeywordQueryContext* context);
uint32_t EffectArchetypes_GetAssociatedFormType(int32_t archetype);

bool EffectSetting::EffectSetting_HasKeyword(const Form* keyword, const KeywordQueryContext* context) const
{
    bool hasKeyword = BGSKeywordForm_HasKeyword(this, keyword, context);
    if (!hasKeyword && EffectArchetypes_GetAssociatedFormType(GetArchetype()) == 4 && keyword)
    {
        const Form* associated = GetAssociatedForm();
        if (!associated || associated->type != 4)
            associated = 0;
        hasKeyword = keyword == associated;
    }
    return hasKeyword;
}
}   // namespace f4m_14006fd50

// @f4 0x14006fdd0
// EffectSetting::GetSound   effectsetting.cpp:817
namespace f4m_14006fdd0 {
struct Cls_14006fdd0 {
    uint8_t unk00[0x180];
    uint8_t* unk180;
    uint8_t unk188[8];
    uint32_t unk190;
};

extern "C" void* EffectSetting_GetSound(Cls_14006fdd0* self, uint32_t key)
{
    uint32_t count = self->unk190;
    void* result = nullptr;
    uint32_t i = 0;
    do {
        if (i >= count) {
            break;
        }
        uint64_t idx = static_cast<uint64_t>(i) + static_cast<uint64_t>(i);
        if (*reinterpret_cast<uint32_t*>(self->unk180 + idx * 8) == key) {
            result = *reinterpret_cast<void**>(self->unk180 + idx * 8 + 8);
        }
        ++i;
    } while (result == nullptr);
    return result;
}
}   // namespace f4m_14006fdd0

// @f4 0x14006fe10
// EffectSetting::SetSound   effectsetting.cpp:831
namespace f4m_14006fe10 {
namespace MagicSystem {
enum SoundID { kSoundNone };
}

class BGSSoundDescriptorForm;

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    T* begin() { return static_cast<T*>(this->data); }
};

struct EffectSettingBase {
    void* formVtable;
    uint64_t formData[3];
    void* fullNameVtable;
    uint64_t fullName;
    void* displayVtable;
    uint64_t displayObject;
    void* keywordVtable;
    uint64_t keywords[3];
    void* pFilterValidationFunction;
    void* pFilterValidationItem;
    uint64_t data[32];
    uint64_t counterEffects[2];
};

class EffectSetting : public EffectSettingBase {
public:
    struct SoundPair {
        MagicSystem::SoundID id;
        BGSSoundDescriptorForm* sound;
    };
    void SetSound(MagicSystem::SoundID aeID, BGSSoundDescriptorForm* apSound);
    BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator> EffectSounds;
};

uint32_t BSTArray_Add_2(void* array, MagicSystem::SoundID id, BGSSoundDescriptorForm* sound);
void BSTArray_Remove(void* array, uint32_t index, uint32_t count);

// src: PC_PDB_2019 0x14006fe10
void EffectSetting::SetSound(MagicSystem::SoundID aeID, BGSSoundDescriptorForm* apSound)
{
    uint32_t i = 0;
    bool found = false;
    while (!found && i < EffectSounds.size) {
        if (EffectSounds.begin()[i].id == aeID)
            found = true;
        else
            ++i;
    }
    if (apSound) {
        if (found)
            EffectSounds.begin()[i].sound = apSound;
        else
            BSTArray_Add_2(&EffectSounds, aeID, apSound);
    } else if (found) {
        BSTArray_Remove(&EffectSounds, i, 1);
    }
}
}   // namespace f4m_14006fe10

// @f4 0x14006fea0
// EffectSetting::GetProjectile   effectsetting.cpp:875
namespace f4m_14006fea0 {
struct Other {
    char pad[0x68];
    void* field68;
};

struct Self {
    char pad[0xe0];
    void* defaultE0;
    char pad2[0x38];
    Other* ptr120;
};

void* EffectSetting_GetProjectile(Self* self, bool useAlt)
{
    void* result = self->defaultE0;
    if (useAlt) {
        Other* o = self->ptr120;
        if (o) {
            void* alt = o->field68;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace f4m_14006fea0

// @f4 0x14006fed0
// EffectSetting::GetExplosion   effectsetting.cpp:889
namespace f4m_14006fed0 {
struct Other {
    char pad[0x70];
    void* field70;
};

struct Self {
    char pad[0xe8];
    void* defaultE8;
    char pad2[0x30];
    Other* ptr120;
};

void* EffectSetting_GetExplosion(Self* self, bool useAlt)
{
    void* result = self->defaultE8;
    if (useAlt) {
        Other* o = self->ptr120;
        if (o) {
            void* alt = o->field70;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace f4m_14006fed0

// @f4 0x14006ff00
// EffectSetting::GetEffectShader   effectsetting.cpp:903
namespace f4m_14006ff00 {
struct Holder {
    char pad[0x28];
    void* field28;
};

struct Other {
    char pad[0x78];
    void* field78;
};

struct Self {
    char pad[0xa8];
    void* fieldA8;
    char pad2[0x70];
    Other* ptr120;
    char pad3[0x10];
    Holder* ptr138;
};

void* EffectSetting_GetEffectShader(Self* self, bool useAlt)
{
    void* result;
    if (self->ptr138)
        result = self->ptr138->field28;
    else
        result = self->fieldA8;
    if (useAlt) {
        Other* o = self->ptr120;
        if (o) {
            void* alt = o->field78;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace f4m_14006ff00

// @f4 0x14006ff40
// EffectSetting::GetHitEffectArt   effectsetting.cpp:917
namespace f4m_14006ff40 {
struct Holder {
    char pad[0x20];
    void* field20;
};

struct Other {
    char pad[0x80];
    void* field80;
};

struct Self {
    char pad[0x108];
    void* field108;
    char pad2[0x10];
    Other* ptr120;
    char pad3[0x10];
    Holder* ptr138;
};

void* EffectSetting_GetHitEffectArt(Self* self, bool useAlt)
{
    void* result;
    if (self->ptr138)
        result = self->ptr138->field20;
    else
        result = self->field108;
    if (useAlt) {
        Other* o = self->ptr120;
        if (o) {
            void* alt = o->field80;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace f4m_14006ff40

// @f4 0x14006ff80
// EffectSetting::GetImpactDataSet   effectsetting.cpp:931
namespace f4m_14006ff80 {
struct Other {
    char pad[0x88];
    void* field88;
};

struct Self {
    char pad[0x110];
    void* field110;
    char pad2[8];
    Other* ptr120;
};

void* EffectSetting_GetImpactDataSet(Self* self, bool useAlt)
{
    void* result = self->field110;
    if (useAlt) {
        Other* o = self->ptr120;
        if (o) {
            void* alt = o->field88;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace f4m_14006ff80

// @f4 0x14006ffb0
// EffectSetting::DoesExplosionHandleMagicFindTargets   effectsetting.cpp:973
namespace f4m_14006ffb0 {
struct Other {
    char pad[0x134];
    unsigned int flags;
};

struct Self {
    char pad[0xe8];
    Other* ptrE8;
};

bool EffectSetting_DoesExplosionHandleMagicFindTargets(Self* self)
{
    Other* o = self->ptrE8;
    if (o) {
        unsigned int bits = o->flags;
        unsigned char bit = (unsigned char)(bits >> 7);
        if (bit & 1)
            return true;
    }
    return false;
}
}   // namespace f4m_14006ffb0

// @f4 0x14006ffe0
// EffectSetting::IsHitEffectArtScaleOverridden   effectsetting.cpp:943
namespace f4m_14006ffe0 {
struct ReferenceState
{
    uint8_t stateHeader[0x80];
    void* activeObject;
    void* auxiliaryObject;
    uint8_t flags;
};

struct ObjectReference
{
    uint8_t referenceHeader[0x120];
    ReferenceState* state;
};

bool EffectSetting_IsHitEffectArtScaleOverridden(const ObjectReference* reference)
{
    const ReferenceState* state = reference->state;
    if (state && state->activeObject && !(state->flags & 1))
        return true;
    return false;
}
}   // namespace f4m_14006ffe0

// @f4 0x140070010
// EffectSetting::IsProjectileScaleOverridden   effectsetting.cpp:949
namespace f4m_140070010 {
struct Other {
    char pad[0x68];
    void* ptr68;
    char pad2[0x20];
    unsigned int dword90;
};

struct Self {
    char pad[0x120];
    Other* ptr120;
};

bool EffectSetting_IsProjectileScaleOverridden(Self* self)
{
    Other* o = self->ptr120;
    if (o) {
        if (o->ptr68) {
            unsigned int bits = o->dword90;
            unsigned char bit = (unsigned char)(bits >> 1);
            if (!(bit & 1))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140070010

// @f4 0x140070040
// EffectSetting::IsExplosionScaleOverridden   effectsetting.cpp:955
namespace f4m_140070040 {
struct Other {
    char pad[0x70];
    void* ptr70;
    char pad2[0x18];
    unsigned int dword90;
};

struct Self {
    char pad[0x120];
    Other* ptr120;
};

bool EffectSetting_IsExplosionScaleOverridden(Self* self)
{
    Other* o = self->ptr120;
    if (o) {
        if (o->ptr70) {
            unsigned int bits = o->dword90;
            unsigned char bit = (unsigned char)(bits >> 2);
            if (!(bit & 1))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140070040

// @f4 0x140070070
// EffectSetting::RewardsSkillUseWithoutTarget   effectsetting.cpp:961
namespace f4m_140070070 {
bool EffectArchetypes_IsFlagSet(int index, int mask);

// Stand-in for the owner class until include/ defines it.
struct FlagTestOwner {
    uint8_t unknown0[0xd0];
    int flagIndex; // selects an entry in the global flag array
};

// Tests whether flag 0x100 is set on the entry this object indexes.
bool EffectSetting_RewardsSkillUseWithoutTarget(FlagTestOwner* self)
{
    return EffectArchetypes_IsFlagSet(self->flagIndex, 0x100);
}
}   // namespace f4m_140070070

// @f4 0x140070090
// EffectSetting::CheckConditions   effectsetting.cpp:967
namespace f4m_140070090 {
struct Object;

struct Object
{
    uint8_t pad0[0x1a8];
    unsigned char m8; // +0x8
};

void TESCondition_IsTrue(void*);

void EffectSetting_CheckConditions(Object* apArg1)
{
    TESCondition_IsTrue(&apArg1->m8);
}
}   // namespace f4m_140070090

// @f4 0x1400700b0
// EffectSetting::IsAssociatedItemLoaded   effectsetting.cpp:707
namespace f4m_1400700b0 {
class EffectSetting;

uint32_t EffectSetting_IsAssociatedItemLoaded(const EffectSetting* setting)
{
    return *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x1a4) > 0;
}
}   // namespace f4m_1400700b0

// @f4 0x1400700d0
// EffectSetting::IsAssociatedItemQueued   effectsetting.cpp:714
namespace f4m_1400700d0 {
class EffectSetting;

uint32_t EffectSetting_IsAssociatedItemQueued(const EffectSetting* setting)
{
    return *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x1a4) < 0;
}
}   // namespace f4m_1400700d0

// @f4 0x1400700f0
// EffectSetting::IncAssociatedItemLoadedCount   effectsetting.cpp:658
namespace f4m_1400700f0 {
struct S1A4 { char pad[0x1a4]; int v; };

int FUN_1400700F0(S1A4* self)
{
    int v = self->v;
    if (v < 0) { v--; self->v = v; return v; }
    v++; self->v = v; return v;
}
}   // namespace f4m_1400700f0

// @f4 0x140070120
// EffectSetting::DecAssociatedItemLoadedCount   effectsetting.cpp:671
namespace f4m_140070120 {
struct S1A4 { char pad[0x1a4]; int v; };

int EffectSetting_DecAssociatedItemLoadedCount(S1A4* self)
{
    int v = self->v;
    if (v < 0) { v++; self->v = v; return v; }
    if (v > 0) { v--; self->v = v; }
    return v;
}
}   // namespace f4m_140070120

// @f4 0x140070150
// EffectSetting::QueueAssociatedItem   effectsetting.cpp:687
namespace f4m_140070150 {
// Decrements the signed 32-bit counter stored at offset 0x1a4 when it is not positive.
void EffectSetting_QueueAssociatedItem(char* self)
{
    int32_t* counter = reinterpret_cast<int32_t*>(self + 0x1a4);
    if (*counter <= 0) {
        --*counter;
    }
}
}   // namespace f4m_140070150

// @f4 0x140070170
// EffectSetting::QueueAssociatedItemFinished   effectsetting.cpp:699
namespace f4m_140070170 {
struct S1A4 { char pad[0x1a4]; int v; };

int EffectSetting_QueueAssociatedItemFinished(S1A4* self)
{
    int v = self->v;
    v = abs(v);
    self->v = v;
    return v;
}
}   // namespace f4m_140070170

// @f4 0x140070190
// EffectSetting::IsEffectLoaded   effectsetting.cpp:767
namespace f4m_140070190 {
class EffectSetting;

uint32_t EffectSetting_IsEffectLoaded(const EffectSetting* setting)
{
    return *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x1a0) > 0;
}
}   // namespace f4m_140070190

// @f4 0x1400701b0
// EffectSetting::IsEffectQueued   effectsetting.cpp:774
namespace f4m_1400701b0 {
class EffectSetting;

uint32_t EffectSetting_IsEffectQueued(const EffectSetting* setting)
{
    return *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x1a0) < 0;
}
}   // namespace f4m_1400701b0

// @f4 0x1400701d0
// EffectSetting::IncEffectLoadedCount   effectsetting.cpp:721
namespace f4m_1400701d0 {
struct S1A0 { char pad[0x1a0]; int v; };

int FUN_1400701D0(S1A0* self)
{
    int v = self->v;
    if (v < 0) { v--; self->v = v; return v; }
    v++; self->v = v; return v;
}
}   // namespace f4m_1400701d0

// @f4 0x140070200
// EffectSetting::DecEffectLoadedCount   effectsetting.cpp:734
namespace f4m_140070200 {
struct S1A0 { char pad[0x1a0]; int v; };

int EffectSetting_DecEffectLoadedCount(S1A0* self)
{
    int v = self->v;
    if (v < 0) { v++; self->v = v; return v; }
    if (v > 0) { v--; self->v = v; }
    return v;
}
}   // namespace f4m_140070200

// @f4 0x140070230
// EffectSetting::QueueEffect   effectsetting.cpp:746
namespace f4m_140070230 {
struct S1A0 { char pad[0x1a0]; int v; };

int EffectSetting_QueueEffect(S1A0* self)
{
    int v = self->v;
    if (v <= 0) { v--; self->v = v; }
    return v;
}
}   // namespace f4m_140070230

// @f4 0x140070250
// EffectSetting::QueueEffectFinished   effectsetting.cpp:758
namespace f4m_140070250 {
struct S1A0 { char pad[0x1a0]; int v; };

int EffectSetting_QueueEffectFinished(S1A0* self)
{
    int v = self->v;
    v = abs(v);
    self->v = v;
    return v;
}
}   // namespace f4m_140070250

// @f4 0x140070270
// EffectSetting::SoundPair::LoadFrom   effectsetting.cpp:980
namespace f4m_140070270 {
struct Reader { char pad[0x10]; uint8_t* cur; };

struct Dest {
    uint8_t b0, b1, b2, b3;
    char gap[4];
    uint64_t q8;
};

union U32 { uint32_t v; uint8_t b[4]; };

void EffectSetting_SoundPair_LoadFrom(Dest* dst, Reader* r)
{
    dst->b0 = *r->cur++;
    dst->b1 = *r->cur++;
    dst->b2 = *r->cur++;
    dst->b3 = *r->cur++;
    U32 tmp;
    tmp.v = 0;
    tmp.b[0] = *r->cur++;
    tmp.b[1] = *r->cur++;
    tmp.b[2] = *r->cur++;
    tmp.b[3] = *r->cur++;
    dst->q8 = tmp.v;
}
}   // namespace f4m_140070270

// @f4 0x140070310
// EffectSettingDataSaveStruct::EffectSettingDataSaveStruct   effectsetting.cpp:56
namespace f4m_140070310 {
// src: reasoned name; clears an eight-byte value and returns its storage.
void* ClearValueStorage(void* storage)
{
    return memset(storage, 0, sizeof(uint64_t));
}
}   // namespace f4m_140070310

// @f4 0x140070320
// EffectSettingDataSaveStruct::EffectSettingDataSaveStruct   effectsetting.cpp:61
namespace f4m_140070320 {
struct EffectForm {
    unsigned char formHeader[0x14];
    unsigned formID;
};

struct EffectSettingData {
    unsigned flags;
    float baseCost;
    EffectForm* associatedForm;
    EffectForm* associatedSkill;
    EffectForm* resistVariable;
    short numCounterEffects;
    EffectForm* light;
    float taperWeight;
    EffectForm* effectShader;
    EffectForm* enchantEffect;
    unsigned minimumSkill;
    unsigned spellmakingArea;
    float spellmakingChargeTime;
    float taperCurve;
    float taperDuration;
    float secondaryAVWeight;
    unsigned archetype;
    EffectForm* primaryAV;
    EffectForm* projectileBase;
    EffectForm* explosion;
    unsigned castingType;
    unsigned delivery;
    EffectForm* secondaryAV;
    EffectForm* castingArt;
    EffectForm* hitEffectArt;
    EffectForm* impactDataSet;
    float skillUsageMult;
    EffectForm* dualCastData;
    float dualCastScale;
    EffectForm* enchantEffectArt;
    EffectForm* hitVisuals;
    EffectForm* enchantVisuals;
    EffectForm* equipAbility;
    EffectForm* imageSpaceMod;
    EffectForm* perk;
    unsigned castingSoundLevel;
    float aiScore;
    float aiDelayTime;
};

struct EffectSettingRecord {
    unsigned flags;
    float baseCost;
    unsigned associatedForm;
    unsigned associatedSkill;
    unsigned resistVariable;
    short numCounterEffects;
    unsigned light;
    float taperWeight;
    unsigned effectShader;
    unsigned enchantEffect;
    unsigned minimumSkill;
    unsigned spellmakingArea;
    float spellmakingChargeTime;
    float taperCurve;
    float taperDuration;
    float secondaryAVWeight;
    unsigned archetype;
    unsigned primaryAV;
    unsigned projectileBase;
    unsigned explosion;
    unsigned castingType;
    unsigned delivery;
    unsigned secondaryAV;
    unsigned castingArt;
    unsigned hitEffectArt;
    unsigned impactDataSet;
    float skillUsageMult;
    unsigned dualCastData;
    float dualCastScale;
    unsigned enchantEffectArt;
    unsigned hitVisuals;
    unsigned enchantVisuals;
    unsigned equipAbility;
    unsigned imageSpaceMod;
    unsigned perk;
    unsigned castingSoundLevel;
    float aiScore;
    float aiDelayTime;
};

EffectSettingRecord* EffectSettingDataSaveStruct_ctor(EffectSettingRecord* record, const EffectSettingData* data)
{
    record->flags = data->flags;
    record->baseCost = data->baseCost;
    record->associatedForm = data->associatedForm ? data->associatedForm->formID : 0;
    record->associatedSkill = data->associatedSkill ? data->associatedSkill->formID : 0;
    record->resistVariable = data->resistVariable ? data->resistVariable->formID : 0;
    record->numCounterEffects = data->numCounterEffects;
    record->light = data->light ? data->light->formID : 0;
    record->taperWeight = data->taperWeight;
    record->effectShader = data->effectShader ? data->effectShader->formID : 0;
    record->enchantEffect = data->enchantEffect ? data->enchantEffect->formID : 0;
    record->minimumSkill = data->minimumSkill;
    record->spellmakingArea = data->spellmakingArea;
    record->spellmakingChargeTime = data->spellmakingChargeTime;
    record->taperCurve = data->taperCurve;
    record->taperDuration = data->taperDuration;
    record->secondaryAVWeight = data->secondaryAVWeight;
    record->archetype = data->archetype;
    record->primaryAV = data->primaryAV ? data->primaryAV->formID : 0;
    record->projectileBase = data->projectileBase ? data->projectileBase->formID : 0;
    record->explosion = data->explosion ? data->explosion->formID : 0;
    record->castingType = data->castingType;
    record->delivery = data->delivery;
    record->secondaryAV = data->secondaryAV ? data->secondaryAV->formID : 0;
    record->castingArt = data->castingArt ? data->castingArt->formID : 0;
    record->hitEffectArt = data->hitEffectArt ? data->hitEffectArt->formID : 0;
    record->impactDataSet = data->impactDataSet ? data->impactDataSet->formID : 0;
    record->skillUsageMult = data->skillUsageMult;
    record->dualCastData = data->dualCastData ? data->dualCastData->formID : 0;
    record->dualCastScale = data->dualCastScale;
    record->enchantEffectArt = data->enchantEffectArt ? data->enchantEffectArt->formID : 0;
    record->hitVisuals = data->hitVisuals ? data->hitVisuals->formID : 0;
    record->enchantVisuals = data->enchantVisuals ? data->enchantVisuals->formID : 0;
    record->equipAbility = data->equipAbility ? data->equipAbility->formID : 0;
    record->imageSpaceMod = data->imageSpaceMod ? data->imageSpaceMod->formID : 0;
    record->perk = data->perk ? data->perk->formID : 0;
    record->castingSoundLevel = data->castingSoundLevel;
    record->aiScore = data->aiScore;
    record->aiDelayTime = data->aiDelayTime;
    return record;
}
}   // namespace f4m_140070320

// @f4 0x140070580
// EffectSettingDataSaveStruct::CopyTo   effectsetting.cpp:103
namespace f4m_140070580 {
void EffectSettingDataSaveStruct_CopyTo(uint32_t *argument1,uint32_t *argument2)



{

  *argument2 = *argument1;

  argument2[1] = argument1[1];

  *(uint64_t *)(argument2 + 2) = (uint64_t)(uint32_t)argument1[2];

  *(uint64_t *)(argument2 + 4) = (uint64_t)(uint32_t)argument1[3];

  *(uint64_t *)(argument2 + 6) = (uint64_t)(uint32_t)argument1[4];

  *(uint16_t *)(argument2 + 8) = *(uint16_t *)(argument1 + 5);

  *(uint64_t *)(argument2 + 10) = (uint64_t)(uint32_t)argument1[6];

  argument2[0xc] = argument1[7];

  *(uint64_t *)(argument2 + 0xe) = (uint64_t)(uint32_t)argument1[8];

  *(uint64_t *)(argument2 + 0x10) = (uint64_t)(uint32_t)argument1[9];

  argument2[0x12] = argument1[10];

  argument2[0x13] = argument1[0xb];

  argument2[0x14] = argument1[0xc];

  argument2[0x15] = argument1[0xd];

  argument2[0x16] = argument1[0xe];

  argument2[0x17] = argument1[0xf];

  argument2[0x18] = argument1[0x10];

  *(uint64_t *)(argument2 + 0x1a) = (uint64_t)(uint32_t)argument1[0x11];

  *(uint64_t *)(argument2 + 0x1c) = (uint64_t)(uint32_t)argument1[0x12];

  *(uint64_t *)(argument2 + 0x1e) = (uint64_t)(uint32_t)argument1[0x13];

  argument2[0x20] = argument1[0x14];

  argument2[0x21] = argument1[0x15];

  *(uint64_t *)(argument2 + 0x22) = (uint64_t)(uint32_t)argument1[0x16];

  *(uint64_t *)(argument2 + 0x24) = (uint64_t)(uint32_t)argument1[0x17];

  *(uint64_t *)(argument2 + 0x26) = (uint64_t)(uint32_t)argument1[0x18];

  *(uint64_t *)(argument2 + 0x28) = (uint64_t)(uint32_t)argument1[0x19];

  argument2[0x2a] = argument1[0x1a];

  *(uint64_t *)(argument2 + 0x2c) = (uint64_t)(uint32_t)argument1[0x1b];

  argument2[0x2e] = argument1[0x1c];

  *(uint64_t *)(argument2 + 0x30) = (uint64_t)(uint32_t)argument1[0x1d];

  *(uint64_t *)(argument2 + 0x32) = (uint64_t)(uint32_t)argument1[0x1e];

  *(uint64_t *)(argument2 + 0x34) = (uint64_t)(uint32_t)argument1[0x1f];

  *(uint64_t *)(argument2 + 0x36) = (uint64_t)(uint32_t)argument1[0x20];

  *(uint64_t *)(argument2 + 0x38) = (uint64_t)(uint32_t)argument1[0x21];

  *(uint64_t *)(argument2 + 0x3a) = (uint64_t)(uint32_t)argument1[0x22];

  argument2[0x3c] = argument1[0x23];

  argument2[0x3d] = argument1[0x24];

  argument2[0x3e] = argument1[0x25];

  return;

}
}   // namespace f4m_140070580

// @f4 0x1400706d0
// <lambda_eec18c97a8f89e3eab12a63e9bf5fa3f>::<lambda_eec18c97a8f89e3eab12a63e9bf5fa3f>   bsqueuedresourcecollection.h:216
namespace f4m_1400706d0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_eec18c97_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1400706d0

// @f4 0x1400706e0
// <lambda_eec18c97a8f89e3eab12a63e9bf5fa3f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400706e0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_eec18c97_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400706e0

// @f4 0x140070760
// <lambda_b83466ef423193a7346d2356d127a336>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140070760 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b83466ef_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140070760

// @f4 0x1400707f0
// <lambda_df3495162f0beb30e3a53a3d5beba9bf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400707f0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_df349516_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400707f0

// @f4 0x140070810
// <lambda_df3495162f0beb30e3a53a3d5beba9bf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140070810 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_df349516(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140070810

// @f4 0x140070840
// <lambda_eb52168df79ee686cf066cfdae39f517>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140070840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_eb52168d_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140070840

// @f4 0x140070890
// <lambda_eb52168df79ee686cf066cfdae39f517>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140070890 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_eb52168d(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140070890

// @f4 0x140070940
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::Add<enum MagicSystem::SoundID,BGSSoundDescriptorForm *>   bstarray.inl:641
namespace f4m_140070940 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};



unsigned int BSTArray_Add_2(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	v1->u8 = auiArg2;
	}
	}
	return r0;
}
}   // namespace f4m_140070940

// @f4 0x140070bd0
// TESFile::GetChunkDataStructArrayStream<EffectSetting::SoundPair>   tesfile.h:665
namespace f4m_140070bd0 {
struct PluginFile;

struct ScratchBuffer
{
    uint8_t* data;
    uint32_t size;
};

struct SubrecordHeader
{
    uint16_t recordTag;
    uint32_t compressionFlags;
    uint32_t size;
};

struct SubrecordReader
{
    const uint8_t* cursor;
    uint16_t recordTag;

    void ReadByte(uint8_t& destination)
    {
        uint8_t byte = *cursor;
        ++cursor;
        destination = byte;
    }

    void ReadWord(void* destination)
    {
        uint8_t* bytes = static_cast<uint8_t*>(destination);
        ReadByte(bytes[0]);
        ReadByte(bytes[1]);
        ReadByte(bytes[2]);
        ReadByte(bytes[3]);
    }
};

struct LoadedEntry
{
    uint8_t payload[4];
    uint64_t identifier;
};

struct BufferedSubrecord
{
    ScratchBuffer storage;
    SubrecordReader reader;
};

void BSStreamer_ScrapAllocator_Allocate(BufferedSubrecord* buffer);
void BSStreamer_ScrapAllocator_Free(BufferedSubrecord* buffer);
bool TESFile_GetChunkData(PluginFile* file, void* buffer, uint32_t size);

bool TESFile_GetChunkDataStructArrayStream(PluginFile* file, LoadedEntry* entries, uint32_t count)
{
    const SubrecordHeader& subrecord = *reinterpret_cast<const SubrecordHeader*>(
        reinterpret_cast<const uint8_t*>(file) + 0x2b0);
    BufferedSubrecord buffer;
    buffer.storage.size = subrecord.size;
    BSStreamer_ScrapAllocator_Allocate(&buffer);

    buffer.reader.cursor = buffer.storage.data;
    buffer.reader.recordTag = subrecord.recordTag;
    bool loaded = TESFile_GetChunkData(file, buffer.storage.data, subrecord.size);
    if (loaded)
    {
        for (uint32_t index = 0; index < count; ++index)
        {
            uint32_t identifier = 0;
            buffer.reader.ReadWord(entries[index].payload);
            buffer.reader.ReadWord(&identifier);
            entries[index].identifier = identifier;
        }
    }

    BSStreamer_ScrapAllocator_Free(&buffer);
    return loaded;
}
}   // namespace f4m_140070bd0

// @f4 0x140070dc0
// TESForm::InitItemT<TESForm>   tesform.h:1236
namespace f4m_140070dc0 {
extern "C" {
void* TESForm_GetFile(void* context, int32_t index);
void TESForm_AddCompileIndex(uint32_t* id, void* mapping);
void* TESForm_GetFormByNumericID(uint32_t id);
}

// src: reasoned name
bool ResolveStoredFormID(void* context, uint64_t* storedForm, uint32_t* formID)
{
    *formID = static_cast<uint32_t>(*storedForm);
    if (*formID && context) {
        TESForm_AddCompileIndex(formID, TESForm_GetFile(context, -1));
        void* form = TESForm_GetFormByNumericID(*formID);
        *storedForm = reinterpret_cast<uint64_t>(form);
        return form != nullptr;
    }
    return true;
}
}   // namespace f4m_140070dc0

// @f4 0x140070e20
// TESForm::InitItemT<TESForm>   tesform.h:1195
namespace f4m_140070e20 {
void* TESForm_GetFile(void* form, int32_t index);     // TESForm::GetFile
void TESForm_AddCompileIndex(uint32_t& index, void* file);    // TESForm::AddCompileIndex
void* TESForm_GetFormByNumericID(uint32_t formId);

// A slot that holds either the form id read from it or the form resolved into it.
union FormIdSlot
{
    void* form;       // 00
    uint32_t formId;  // 00
};

// The form stored in the slot is looked up through its own file's compile index,
// which the caller also gets back. Returns false when nothing was found, true when
// there was nothing to look up.
bool TESForm_InitItemT(FormIdSlot* slot, uint32_t* outIndex, void* form)
{
    uint32_t index = slot->formId;
    *outIndex = index;
    if (index == 0 || form == nullptr)
        return true;

    void* file = TESForm_GetFile(form, -1);
    TESForm_AddCompileIndex(*outIndex, file);
    void* result = TESForm_GetFormByNumericID(*outIndex);
    slot->form = result;
    return result != 0;
}
}   // namespace f4m_140070e20

// @f4 0x140070ee0
// TESForm::InitItemTT<ActorValueInfo,TESForm::DefaultFormIDResolver<ActorValueInfo> >   tesform.h:1165
namespace f4m_140070ee0 {
class ActorValueInfo : public TESForm {};
struct PluginFile;

PluginFile* TESForm_GetFile(PluginFile* file, int32_t masterIndex);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);

union ActorValueReference
{
    uint32_t formId;
    ActorValueInfo* value;
};

bool TESForm_InitItemTT(ActorValueReference* reference, uint32_t* formId, PluginFile* file)
{
    *formId = reference->formId;
    if (*formId && file)
    {
        TESForm_AddCompileIndex(formId, TESForm_GetFile(file, -1));
        ActorValueInfo* resolved = dynamic_cast<ActorValueInfo*>(TESForm_GetFormByNumericID(*formId));
        reference->value = resolved;
        return resolved ? true : false;
    }
    return true;
}
}   // namespace f4m_140070ee0

// @f4 0x140070f60
// TESForm::InitItemTT<BGSDualCastData,TESForm::DefaultFormIDResolver<BGSDualCastData> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSDualCastData_DEFINED")
namespace f4m_140070f60 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSDualCastData_DEFINED
#define F4_FORM_REFERENCE_BGSDualCastData_DEFINED
class BGSDualCastData : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_2(FormReference<BGSDualCastData>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSDualCastData*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140070f60
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSDualCastData_DEFINED")

// @f4 0x140070fe0
// TESForm::InitItemTT<BGSPerk,TESForm::DefaultFormIDResolver<BGSPerk> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSPerk_DEFINED")
namespace f4m_140070fe0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSPerk_DEFINED
#define F4_FORM_REFERENCE_BGSPerk_DEFINED
class BGSPerk : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_3(FormReference<BGSPerk>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSPerk*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140070fe0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSPerk_DEFINED")

// @f4 0x140071060
// TESForm::InitItemTT<BGSReferenceEffect,TESForm::DefaultFormIDResolver<BGSReferenceEffect> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSReferenceEffect_DEFINED")
namespace f4m_140071060 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSReferenceEffect_DEFINED
#define F4_FORM_REFERENCE_BGSReferenceEffect_DEFINED
class BGSReferenceEffect : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_4(FormReference<BGSReferenceEffect>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSReferenceEffect*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140071060
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSReferenceEffect_DEFINED")

// @f4 0x1400710e0
// TESForm::InitItemTT<TESForm,TESForm::DefaultFormIDResolver<TESForm> >   tesform.h:1165
namespace f4m_1400710e0 {
struct Form;
struct LoadBuffer;
struct LoadContext;

union FormHandle
{
    uint32_t serializedId;
    Form* form;

    bool TESForm_InitItemTT_5(uint32_t& id, LoadContext* context);
};

LoadBuffer* TESForm_GetFile(LoadContext* context, int32_t sourceIndex);
void TESForm_AddCompileIndex(uint32_t* id, LoadBuffer* buffer);
Form* TESForm_GetFormByNumericID(uint32_t id);

bool FormHandle::TESForm_InitItemTT_5(uint32_t& id, LoadContext* context)
{
    id = serializedId;
    if (id && context)
    {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(context, -1));
        Form* resolved = TESForm_GetFormByNumericID(id);
        form = resolved;
        return resolved != 0;
    }
    return true;
}
}   // namespace f4m_1400710e0

// @f4 0x140071140
// TESForm::InitItemTT<TESImageSpaceModifier,TESForm::DefaultFormIDResolver<TESImageSpaceModifier> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESImageSpaceModifier_DEFINED")
namespace f4m_140071140 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESImageSpaceModifier_DEFINED
#define F4_FORM_REFERENCE_TESImageSpaceModifier_DEFINED
class TESImageSpaceModifier : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_6(FormReference<TESImageSpaceModifier>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESImageSpaceModifier*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140071140
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESImageSpaceModifier_DEFINED")

// @f4 0x1400711c0
// TESForm::InitItemTT<TESObjectLIGH,TESForm::DefaultFormIDResolver<TESObjectLIGH> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectLIGH_DEFINED")
namespace f4m_1400711c0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectLIGH_DEFINED
#define F4_FORM_REFERENCE_TESObjectLIGH_DEFINED
class TESObjectLIGH : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_7(FormReference<TESObjectLIGH>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESObjectLIGH*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400711c0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectLIGH_DEFINED")

// @f4 0x140071270
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140071270 {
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
}   // namespace f4m_140071270

// @f4 0x140071290
// ConcreteFormFactory<EffectSetting,21>::ConcreteFormFactory<EffectSetting,21>   tesform.h:206
namespace f4m_140071290 {
// ConcreteFormFactory<EffectSetting, 21> constructor: 42 bytes
// (src: RTTI). The stored pointer lands at offset 8 through the
// base, this class's vtable is installed next, and the body hands
// the form type and the object to IFormFactory_RegisterFormFactory. Neither type is in
// the shared headers yet, so only what this function needs is
// declared here.

class EffectSetting;

template <typename T, int N>
struct ConcreteFormFactory;

void IFormFactory_RegisterFormFactory(unsigned char formType, void* factory);

struct FactoryStoredPointer
{
    void* stored;

    FactoryStoredPointer(void* value)
        : stored(value)
    {
    }
};

template <>
struct ConcreteFormFactory<EffectSetting, 21> : FactoryStoredPointer
{
    virtual ~ConcreteFormFactory();

    ConcreteFormFactory(void* value);
};

ConcreteFormFactory<EffectSetting, 21>::ConcreteFormFactory(void* value)
    : FactoryStoredPointer(value)
{
    IFormFactory_RegisterFormFactory(21, this);
}
}   // namespace f4m_140071290

// @f4 0x1400712c0
// ConcreteObjectFormFactory<EffectSetting,21,67,2>::ConcreteObjectFormFactory<EffectSetting,21,67,2>   tesform.h:231
namespace f4m_1400712c0 {
class EffectSetting;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { IFormFactory_RegisterFormFactory(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the EffectSetting object factory specialization.
template <>
ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<EffectSetting, 21>(name)
{}
}   // namespace f4m_1400712c0

// @f4 0x140071300
// EffectSetting::EffectSettingData::EffectSettingData   effectsetting.h:593
namespace f4m_140071300 {
struct S1300 {
    uint64_t a00, a08, a10, a18;
    uint16_t a20;
    char pad22[6];
    uint64_t a28;
    uint32_t a30;
    char pad34[4];
    uint64_t a38, a40, a48, a50, a58;
    uint32_t a60;
    char pad64[4];
    uint64_t a68, a70, a78;
    uint32_t a80, a84;
    uint64_t a88, a90, a98, aA0;
    uint32_t aA8;
    char padAC[4];
    uint64_t aB0;
    uint32_t aB8;
    char padBC[4];
    uint64_t aC0, aC8, aD0, aD8, aE0, aE8;
    uint64_t aF0;
    uint32_t aF8;
};

S1300* EffectSetting_EffectSettingData_ctor(S1300* self)
{
    self->a80 = 3;
    self->a84 = 5;
    self->a00 = 0;
    self->a08 = 0;
    self->a10 = 0;
    self->a18 = 0;
    self->a20 = 0;
    self->a28 = 0;
    self->a30 = 0;
    self->a38 = 0;
    self->a40 = 0;
    self->a48 = 0;
    self->a50 = 0;
    self->a58 = 0;
    self->a60 = 0;
    self->a68 = 0;
    self->a70 = 0;
    self->a78 = 0;
    self->a88 = 0;
    self->a90 = 0;
    self->a98 = 0;
    self->aA0 = 0;
    self->aA8 = 0;
    self->aB0 = 0;
    self->aC0 = 0;
    self->aC8 = 0;
    self->aD0 = 0;
    self->aD8 = 0;
    self->aE0 = 0;
    self->aE8 = 0;
    self->aF8 = 0;
    self->aB8 = 0x3f800000u;
    self->aF0 = 1;
    return self;
}
}   // namespace f4m_140071300

// @f4 0x1400713d0
// EffectSetting::SoundPair::SoundPair   effectsetting.h:607
namespace f4m_1400713d0 {
// src: reasoned name (stores an id and a pointer into a node and returns it)
struct TaggedNode
{
    int unk00;
    int unk04;
    void* unk08;
};

TaggedNode* EffectSetting_SoundPair_ctor(TaggedNode* node, int id, void* payload)
{
    node->unk00 = id;
    node->unk08 = payload;
    return node;
}
}   // namespace f4m_1400713d0

// @f4 0x1400713e0
// BSSimpleList<EffectSetting *>::~BSSimpleList<EffectSetting *>   bssimplelist.inl:40
namespace f4m_1400713e0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1400713e0

// @f4 0x140071480
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::~BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140071480 {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void EffectSetting_SoundPairArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140071480

// @f4 0x1400714c0
// ConcreteFormFactory<EffectSetting,21>::~ConcreteFormFactory<EffectSetting,21>   tesform.h:207
namespace f4m_1400714c0 {
class EffectSetting;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<EffectSetting, 21>; unregisters the form factory.
template <>
ConcreteFormFactory<EffectSetting, 21>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(21);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1400714c0

// @f4 0x1400714f0
// ConcreteObjectFormFactory<EffectSetting,21,67,2>::~ConcreteObjectFormFactory<EffectSetting,21,67,2>
namespace f4m_1400714f0 {
class EffectSetting;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(Type));
        IFormFactory_dtor(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the EffectSetting object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_1400714f0

// @f4 0x140071540
// TESForm::DefaultFormIDResolver<ActorValueInfo>::operator()   tesform.h:1147
namespace f4m_140071540 {
class ActorValueInfo : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and ActorValueInfo; looks up a form and checks the requested type.
ActorValueInfo* LookupActorValueInfo(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<ActorValueInfo*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140071540

// @f4 0x140071570
// TESForm::DefaultFormIDResolver<BGSDualCastData>::operator()   tesform.h:1147
namespace f4m_140071570 {
class BGSDualCastData : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSDualCastData; looks up a form and checks the requested type.
BGSDualCastData* LookupDualCastData(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSDualCastData*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140071570

// @f4 0x1400715a0
// TESForm::DefaultFormIDResolver<BGSPerk>::operator()   tesform.h:1147
namespace f4m_1400715a0 {
class BGSPerk : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSPerk; looks up a form and checks the requested type.
BGSPerk* LookupPerk(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSPerk*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1400715a0

// @f4 0x1400715d0
// TESForm::DefaultFormIDResolver<BGSReferenceEffect>::operator()   tesform.h:1147
namespace f4m_1400715d0 {
class BGSReferenceEffect : public TESForm
{
};

struct FormID
{
    uint32_t value;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

BGSReferenceEffect* TESForm_DefaultFormIDResolver_op_call(const void* resolver, const FormID& formID)
{
    return dynamic_cast<BGSReferenceEffect*>(TESForm_GetFormByNumericID(formID.value));
}
}   // namespace f4m_1400715d0

// @f4 0x140071610
// TESForm::DefaultFormIDResolver<TESImageSpaceModifier>::operator()   tesform.h:1147
namespace f4m_140071610 {
class TESImageSpaceModifier : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and TESImageSpaceModifier; looks up a form and checks the requested type.
TESImageSpaceModifier* LookupImageSpaceModifier(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<TESImageSpaceModifier*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140071610

// @f4 0x140071640
// TESForm::DefaultFormIDResolver<TESObjectLIGH>::operator()   tesform.h:1147
namespace f4m_140071640 {
class TESObjectLIGH : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and TESObjectLIGH; looks up a form and checks the requested type.
TESObjectLIGH* LookupLightForm(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<TESObjectLIGH*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140071640

// @f4 0x1400716a0
// BSSimpleList<EffectSetting *>::`scalar deleting destructor'
namespace f4m_1400716a0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1400716a0 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1400716a0* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls1400716a0* Cls1400716a0::BSSimpleList_scalar_deleting_destructor(int flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1400716a0

// @f4 0x140071700
// ConcreteFormFactory<EffectSetting,21>::`scalar deleting destructor'
namespace f4m_140071700 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for EffectSetting (form type 0x15).
struct EffectSettingFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c4e698; // ConcreteFormFactory<EffectSetting, 21> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(EffectSettingFormFactory* factory);

// src: RTTI ConcreteFormFactory<EffectSetting,21> (scalar deleting destructor)
EffectSettingFormFactory* EffectSettingFormFactory_DeletingDestructor(EffectSettingFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c4e698;
    IFormFactory_UnregisterFormFactory(0x15);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_140071700

// @f4 0x140071770
// ConcreteObjectFormFactory<EffectSetting,21,67,2>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140071770 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class EffectSetting;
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

ConcreteFormFactory<EffectSetting, 21>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<EffectSetting, 21>* object, unsigned int flags)
{
    object->ConcreteFormFactory<EffectSetting, 21>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140071770
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1400717e0
// EffectSetting::`scalar deleting destructor'
namespace f4m_1400717e0 {
class EffectSetting {
public:
    void* EffectSetting_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void EffectSetting_dtor(void* object);

void* EffectSetting::EffectSetting_scalar_deleting_destructor(unsigned int flags)
{
    EffectSetting_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400717e0

// @f4 0x140071840
// TESForm::Activate   tesform.h:894
namespace f4m_140071840 {
// Always false (a trivial override).
bool TESForm_Activate()
{
    return false;
}
}   // namespace f4m_140071840

// @f4 0x140071850
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140071850 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_140071850

// @f4 0x1400718c0
// BSSimpleList<EffectSetting *>::AddHead   bssimplelist.inl:93
namespace f4m_1400718c0 {
struct Effect;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);

struct EffectNode
{
    Effect* effect;
    EffectNode* next;

    explicit EffectNode(Effect* value) : effect(value), next(0) {}
};

inline void* AllocateEffectNode()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, sizeof(EffectNode), 0, false);
}

typedef EffectNode* (*MakeEffectNode)(Effect* previous, void* context);

void BSSimpleList_AddHead(EffectNode* head, const EffectNode& replacement,
                    MakeEffectNode makeNode, void* context)
{
    Effect* incoming = replacement.effect;
    if (incoming)
    {
        if (head->effect)
        {
            EffectNode* saved;
            if (makeNode)
                saved = makeNode(head->effect, context);
            else
                saved = new (AllocateEffectNode()) EffectNode(head->effect);
            saved->next = head->next;
            head->next = saved;
            incoming = replacement.effect;
        }
        head->effect = incoming;
    }
}
}   // namespace f4m_1400718c0

// @f4 0x140071960
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140071960 {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EffectSetting_SoundPairArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(EffectSetting::SoundPair) */);
}
}   // namespace f4m_140071960

// @f4 0x1400719a0
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400719a0 {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void EffectSetting_SoundPairArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400719a0

// @f4 0x1400719d0
// ConcreteFormFactory<EffectSetting,21>::Create   tesform.h:210
namespace f4m_1400719d0 {
class MemoryManager;
class EffectSetting;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern EffectSetting* EffectSetting_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<EffectSetting, static_cast<ENUM_FORM_ID>(21)> {
public:
    virtual EffectSetting* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
EffectSetting* ConcreteFormFactory<EffectSetting, static_cast<ENUM_FORM_ID>(21)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1b0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return EffectSetting_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1400719d0

// @f4 0x140071a30
// BGSKeywordForm::GetDefaultKeyword   bgskeywordform.h:134
namespace f4m_140071a30 {
// EffectSetting, virtual function slot 7. src: RTTI
class EffectSetting {
public:
    virtual int BGSKeywordForm_GetDefaultKeyword();
};

int EffectSetting::BGSKeywordForm_GetDefaultKeyword() {
    return 0;
}
}   // namespace f4m_140071a30

// @f4 0x140071a40
// ConcreteFormFactory<EffectSetting,21>::GetFormID   tesform.h:219
namespace f4m_140071a40 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: EffectSetting factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetEffectSettingFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x15);
}
}   // namespace f4m_140071a40

// @f4 0x140071a50
// ConcreteFormFactory<EffectSetting,21>::GetFormName   tesform.h:215
namespace f4m_140071a50 {
// Virtual slot 2 of the factory: hands back the pointer held at offset 8.
struct Holder
{
    int32_t unk00;
    void *unk08;
};

void *ConcreteFormFactory_GetFormName(Holder *self)
{
    return self->unk08;
}
}   // namespace f4m_140071a50

// @f4 0x140071a60
// BGSExplosion::GetHandlesMagicFindTargets   bgsexplosion.h:216
namespace f4m_140071a60 {
class EffectSetting;

uint32_t BGSExplosion_GetHandlesMagicFindTargets(const EffectSetting* setting)
{
    uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x134);
    return (flags >> 7) & 1;
}
}   // namespace f4m_140071a60

// @f4 0x140071a70
// BSSimpleList<EffectSetting *>::GetItem   bssimplelist.inl:80
namespace f4m_140071a70 {
// Returns the object it is given unchanged.
void* BSSimpleList_GetItem(void* object)
{
    return object;
}
}   // namespace f4m_140071a70

// @f4 0x140071a80
// BGSMenuDisplayObject::GetMenuDisplayObject   bgsmenudisplayobject.h:46
namespace f4m_140071a80 {
struct HolderB
{
    uint64_t unk00;
    void*    unk08;
};

void* BGSMenuDisplayObject_GetMenuDisplayObject(HolderB* self)
{
    return self->unk08;
}
}   // namespace f4m_140071a80

// @f4 0x140071a90
// BGSProjectile::GetMotionType   bgsprojectile.h:198
namespace f4m_140071a90 {
class EffectSetting;

uint32_t BGSProjectile_GetMotionType(const EffectSetting* setting)
{
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0xc0) & 0x7f0000;
}
}   // namespace f4m_140071a90

// @f4 0x140071aa0
// BSSimpleList<EffectSetting *>::GetNext   bssimplelist.inl:86
namespace f4m_140071aa0 {
struct HolderC
{
    uint64_t unk00;
    void*    unk08;
};

void* BSSimpleList_GetNext(HolderC* self)
{
    return self->unk08;
}
}   // namespace f4m_140071aa0

// @f4 0x140071ab0
// ConcreteObjectFormFactory<EffectSetting,21,67,2>::GetObjectCategory   tesform.h:235
namespace f4m_140071ab0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: EffectSetting factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetEffectSettingFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_140071ab0

// @f4 0x140071ac0
// ConcreteObjectFormFactory<EffectSetting,21,67,2>::GetObjectName   tesform.h:233
namespace f4m_140071ac0 {
struct HolderD
{
    void* unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(HolderD* self)
{
    return self->unk08;
}
}   // namespace f4m_140071ac0

// @f4 0x140071ad0
// TESForm::GetObjectTemplate   tesform.h:914
namespace f4m_140071ad0 {
// Returns zero.
int TESForm_GetObjectTemplate() { return 0; }
}   // namespace f4m_140071ad0

// @f4 0x140071ae0
// ConcreteObjectFormFactory<EffectSetting,21,67,2>::GetObjectType   tesform.h:234
namespace f4m_140071ae0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: EffectSetting factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetEffectSettingFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x43);
}
}   // namespace f4m_140071ae0

// @f4 0x140071af0
// TESForm::GetPreviewTransform   tesform.h:916
namespace f4m_140071af0 {
// Returns zero.
int TESForm_GetPreviewTransform() { return 0; }
}   // namespace f4m_140071af0

// @f4 0x140071b00
// TESForm::GetRefCount   tesform.h:664
namespace f4m_140071b00 {
// Returns zero.
int TESForm_GetRefCount() { return 0; }
}   // namespace f4m_140071b00

// @f4 0x140071b10
// EffectSetting::GetSecondaryAVWeight   effectsetting.h:288
namespace f4m_140071b10 {
// Object with an optional attachment at 0xf8 and a value at 0xcc that only counts while attached.
struct AttachedValueOwner
{
    uint8_t header[0xcc];
    float value;       // 0xcc
    uint8_t padd0[0x28];
    void* attachment;  // 0xf8

    float EffectSetting_GetSecondaryAVWeight() const;
};

// Returns the value when something is attached, otherwise zero.
float AttachedValueOwner::EffectSetting_GetSecondaryAVWeight() const
{
    if (attachment)
        return value;
    return 0.0f;
}
}   // namespace f4m_140071b10

// @f4 0x140071b30
// TESForm::GetSoundTagComponent   tesform.h:917
namespace f4m_140071b30 {
class EffectSetting;
class BGSSoundTagComponent;

// src: RTTI and CommonLibF4, TESForm::GetSoundTagComponent, slot 0x46.
extern "C" BGSSoundTagComponent* TESForm_GetSoundTagComponent(EffectSetting*)
{
    return nullptr;
}
}   // namespace f4m_140071b30

// @f4 0x140071b40
// EffectSetting::GetTaperCurve   effectsetting.h:318
namespace f4m_140071b40 {
struct SB40 { char pad[0x70]; uint32_t f70; char pad2[0xc4 - 0x74]; float fC4; };

float FUN_140071B40(SB40* self)
{
    if (!(self->f70 & 0x600)) return self->fC4;
    return 0.0f;
}
}   // namespace f4m_140071b40

// @f4 0x140071b60
// EffectSetting::GetTaperDuration   effectsetting.h:300
namespace f4m_140071b60 {
struct SB60 { char pad[0x70]; uint32_t f70; char pad2[0xc8 - 0x74]; float fC8; };

float FUN_140071B60(SB60* self)
{
    if (!(self->f70 & 0x600)) return self->fC8;
    return 0.0f;
}
}   // namespace f4m_140071b60

// @f4 0x140071b80
// EffectSetting::GetTaperWeight   effectsetting.h:309
namespace f4m_140071b80 {
struct SB80 { char pad[0x70]; uint32_t f70; char pad2[0xa0 - 0x74]; float fA0; };

float FUN_140071B80(SB80* self)
{
    if (!(self->f70 & 0x600)) return self->fA0;
    return 0.0f;
}
}   // namespace f4m_140071b80

// @f4 0x140071ba0
// BGSExplosion::GetType   bgsexplosion.h:210
namespace f4m_140071ba0 {
class EffectSetting;

uint32_t BGSExplosion_GetType(const EffectSetting* setting)
{
    uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x134);
    return (flags >> 7) & 1;
}
}   // namespace f4m_140071ba0

// @f4 0x140071bb0
// EffectSetting::IsAssociatedActorValueUsed   effectsetting.h:672
namespace f4m_140071bb0 {
bool EffectArchetypes_IsFlagSet(uint32_t index, uint32_t mask);

struct Object140071bb0 {
    uint8_t unk000[0xd0];
    uint32_t typeIndex;
};

// Whether the entry this object's type index points at has flag 2 set.
bool EffectSetting_IsAssociatedActorValueUsed(Object140071bb0* object)
{
    return EffectArchetypes_IsFlagSet(object->typeIndex, 2);
}
}   // namespace f4m_140071bb0

// @f4 0x140071bc0
// TESForm::IsBoundObject   tesform.h:653
namespace f4m_140071bc0 {
// Always false (a trivial override).
bool TESForm_IsBoundObject()
{
    return false;
}
}   // namespace f4m_140071bc0

// @f4 0x140071bd0
// BGSDualCastData::IsFlagSet   bgsdualcastdata.h:107
namespace f4m_140071bd0 {
class EffectSetting;

bool BGSDualCastData_IsFlagSet(const EffectSetting* setting, uint32_t mask)
{
    return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x90) & mask) != 0;
}
}   // namespace f4m_140071bd0

// @f4 0x140071be0
// BGSExplosion::IsFlagSet   bgsexplosion.h:196
namespace f4m_140071be0 {
class EffectSetting;

bool BGSExplosion_IsFlagSet(const EffectSetting* setting, uint32_t mask)
{
    return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x134) & mask) != 0;
}
}   // namespace f4m_140071be0

// @f4 0x140071bf0
// EffectSetting::IsFlagSetAll   effectsetting.h:206
namespace f4m_140071bf0 {
class EffectSetting;

// src: reasoned name; requires every requested base-effect flag.
bool HasAllEffectFlags(const EffectSetting* setting, uint32_t mask)
{
    uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x70);
    return (flags & mask) == mask;
}
}   // namespace f4m_140071bf0

// @f4 0x140071c00
// EffectSetting::IsKeywordUsed   effectsetting.h:232
namespace f4m_140071c00 {
class EffectSetting;
extern uint32_t EffectArchetypes_GetAssociatedFormType(uint32_t archetype);

bool EffectSetting_IsKeywordUsed(const EffectSetting* setting)
{
    uint32_t archetype = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0xd0);
    return EffectArchetypes_GetAssociatedFormType(archetype) == 4;
}
}   // namespace f4m_140071c00

// @f4 0x140071c20
// TESForm::IsObject   tesform.h:654
namespace f4m_140071c20 {
// Always false (a trivial override).
bool TESForm_IsObject()
{
    return false;
}
}   // namespace f4m_140071c20

// @f4 0x140071c30
// EffectSetting::IsSecondaryActorValueUsed   effectsetting.h:230
namespace f4m_140071c30 {
bool EffectSetting_IsSecondaryActorValueUsed(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0xd0) == 5;
}
}   // namespace f4m_140071c30

// @f4 0x140071c40
// BSSimpleList<EffectSetting *>::ItemsInList   bssimplelist.inl:218
namespace f4m_140071c40 {
struct Node { uint64_t data; Node* next; };

int FUN_140071C40(Node* p)
{
    int n = 0;
    while (p) {
        if (p->data) ++n;
        p = p->next;
    }
    return n;
}
}   // namespace f4m_140071c40

// @f4 0x140071c60
// TESForm::LoadObjectBound   tesform.h:649
namespace f4m_140071c60 {
// Does nothing (an empty override or callback).
void TESForm_LoadObjectBound()
{
}
}   // namespace f4m_140071c60

// @f4 0x140071c70
// TESForm::LoadPreviewTransform   tesform.h:651
namespace f4m_140071c70 {
// Does nothing (an empty override or callback).
void TESForm_LoadPreviewTransform()
{
}
}   // namespace f4m_140071c70

// @f4 0x140071c80
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140071c80 {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EffectSetting_SoundPairArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(EffectSetting::SoundPair) */);
}
}   // namespace f4m_140071c80

// @f4 0x140071e80
// BSTArray<EffectSetting::SoundPair,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140071e80 {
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
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140071e80

// @f4 0x140071ee0
// BSSimpleList<EffectSetting *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140071ee0 {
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

void BSSimpleList_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140071ee0

// @f4 0x1429a40f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a4100 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a4100

// @f4 0x1429a4100
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a4110 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a4110

// @f4 0x1429a4110
// `anonymous namespace'::`dynamic initializer for 'sEffectSettingFactory''   effectsetting.cpp:52
namespace f4m_1429a4120 {
extern void* sEffectSettingFactory_f;
extern void* DAT_142c4e6e8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sEffectSettingFactory();
int atexit_f(void (*apFunc)());

void init_sEffectSettingFactory()
{
	IFormFactory_RegisterFormFactory(0x15, &sEffectSettingFactory_f);
	sEffectSettingFactory_f = DAT_142c4e6e8;
	atexit_f(destroy_sEffectSettingFactory);
}
}   // namespace f4m_1429a4120

// @f4 0x142b53070
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b53080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b53080

// @f4 0x142b53080
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b53090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b53090
