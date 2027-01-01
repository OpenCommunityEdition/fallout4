#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x1405585a0
// TESShout::Load   tesshout.cpp:79
namespace f4m_1405585b0 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_MDOB = 0x424F444D,
    CHUNK_ETYP = 0x50595445,
    CHUNK_DESC = 0x43534544,
    CHUNK_SNAM = 0x4D414E53,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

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
    void MemoryManager_AutoScrapBuffer_ctor(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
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
    virtual void vf008();
    virtual void vf009();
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

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class TESBoundObject;
class BGSEquipSlot;
class SpellItem;

class BGSMenuDisplayObject
{
public:
    virtual ~BGSMenuDisplayObject();

    TESBoundObject* m_menuDisplayObject;    // 08
};

class BGSEquipType
{
public:
    virtual ~BGSEquipType();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual void SetEquipSlot(BGSEquipSlot* slot);              // slot 8

    BGSEquipSlot* m_equipSlot;              // 08
};

class TESDescription
{
public:
    virtual ~TESDescription();
    void TESDescription_LoadDescriptionData(TESFile* file);                           // loads DESC

    uint8_t pad08[0x18 - 0x08];
};

// One word of a shout.  src: modding community (TESShout::Variation)
struct ShoutVariation
{
    void* m_word;                           // 00
    SpellItem* m_spell;                     // 08
    float m_recoveryTime;                   // 10
};

void TESFile_GetChunkDataStructStream(TESFile* file, ShoutVariation* variation);  // loads one SNAM

class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType, public TESDescription
{
public:
    bool Load(TESFile* file);

    ShoutVariation m_variations[3];         // 68
};

// src: RTTI (TESShout vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESShout::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0x7b)
        return false;
    TESForm_LoadForm(file);
    uint32_t variation = 0;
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
            file->TESFile_GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->TESFullName_LoadFullNameChunk(file);
            break;
        case CHUNK_MDOB: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_menuDisplayObject = (TESBoundObject*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ETYP: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            SetEquipSlot((BGSEquipSlot*)(uintptr_t)formID);
            break;
        }
        case CHUNK_DESC:
            static_cast<TESDescription*>(this)->TESDescription_LoadDescriptionData(file);
            break;
        case CHUNK_SNAM:
            TESFile_GetChunkDataStructStream(file, &m_variations[variation]);
            ++variation;
            break;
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
}   // namespace f4m_1405585b0

// @f4 0x140558840
// TESShout::InitItemImpl   tesshout.cpp:123
namespace f4m_140558850 {
// src: PC_PDB_2019 0x140558850

class TESFile;
class BGSEquipSlot;
class TESBoundObject;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    enum { kFlagInitialized = 3 };

    virtual void InitItemImpl();

    bool GetInitialized() const { return ((formFlags >> kFlagInitialized) & 1) != 0; }
    void SetInitialized(bool abInitialized);
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pSourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t ucUnknown1B;
    uint32_t uiUnknown1C;
};

class SpellItem : public TESForm {
public:
    enum { FORM_TYPE = 0x19 };
};

class TESWordOfPower : public TESForm {
public:
    enum { FORM_TYPE = 0x7A };
};

class TESFullName : public BaseFormComponent {
public:
    const char* pFullName;
};

class BGSMenuDisplayObject : public BaseFormComponent {
public:
    TESBoundObject* pMenuDisplayObject;
};

class BGSEquipType : public BaseFormComponent {
public:
    BGSEquipSlot* pEquipSlot;
};

class TESDescription : public BaseFormComponent {
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    uint32_t uiDescriptionID;
};

class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType, public TESDescription {
public:
    // One of the shout's three variations; the form fields hold form IDs until the shout is initialized.
    struct Variation {
        TESWordOfPower* pWord;
        SpellItem* pSpell;
        float fRecoveryTime;
    };

    virtual void InitItemImpl();

    Variation pVariationsA[3];
};

// Resolves the word and spell form IDs of each variation to their forms, then marks the shout initialized.
void TESShout::InitItemImpl() {
    if (GetInitialized()) {
        return;
    }
    for (int i = 0; i < 3; ++i) {
        uint32_t iid = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pVariationsA[i].pWord));
        if (iid) {
            AddCompileIndex(iid, GetFile(-1));
            TESForm* pForm = GetFormByNumericID(iid);
            if (pForm && pForm->formType == TESWordOfPower::FORM_TYPE) {
                pVariationsA[i].pWord = static_cast<TESWordOfPower*>(pForm);
            } else {
                pVariationsA[i].pWord = nullptr;
            }
        }
        iid = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pVariationsA[i].pSpell));
        if (iid) {
            AddCompileIndex(iid, GetFile(-1));
            TESForm* pForm = GetFormByNumericID(iid);
            if (pForm && pForm->formType == SpellItem::FORM_TYPE) {
                pVariationsA[i].pSpell = static_cast<SpellItem*>(pForm);
            } else {
                pVariationsA[i].pSpell = nullptr;
            }
        }
    }
    SetInitialized(true);
}
}   // namespace f4m_140558850

// @f4 0x140558930
// TESShout::GetHighestKnownVariation   tesshout.cpp:176
namespace f4m_140558940 {
// Vtable entries of TESWordOfPower in their recorded order; GetKnown is the
// method called by the variation scan.  // src: PDB 1.10.155
struct TESWordOfPower {
    virtual void dtr_BaseFormComponent() {}
    virtual unsigned int GetFormComponentType() { return 0; }
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent(void*) {}
    virtual void CopyComponent(void*, void*) {}
    virtual void CopyComponent_2(void*) {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual bool Load(void*) { return false; }
    virtual bool LoadPartial(void*) { return false; }
    virtual bool LoadEdit(void*) { return false; }
    virtual void* CreateDuplicateForm(bool, void*) { return nullptr; }
    virtual bool AddChange(int) { return false; }
    virtual void RemoveChange(int) {}
    virtual bool FindInFileFast(void*) { return false; }
    virtual bool CheckSaveGame(void*) { return false; }
    virtual void SaveGame(void*) {}
    virtual void LoadGame(void*) {}
    virtual void InitLoadGame(void*) {}
    virtual void FinishLoadGame(void*) {}
    virtual void Revert(void*) {}
    virtual void InitItemImpl() {}
    virtual void* GetRevertFile() { return nullptr; }
    virtual void* GetDescriptionOwnerFile() { return nullptr; }
    virtual unsigned int GetSavedFormType() { return 0; }
    virtual void GetFormDetailedString(char*, unsigned int) {}
    virtual bool GetKnown() { return false; }
};

struct TESShout {
    struct Variation {
        TESWordOfPower* pWord;
        void* pSpell;
        float fRecoveryTime;
    };

    char pad00[0x68];
    Variation pVariationsA[3];
};

// TESShout::GetHighestKnownVariation  // src: PDB 1.10.155
unsigned int TESShout_GetHighestKnownVariation(TESShout* pShout)
{
    int highestKnown = 0;
    TESShout::Variation* pVariationsA = pShout->pVariationsA;
    for (__int64 i = 0; i < 3; ++i) {
        if (pVariationsA->pWord != nullptr && !pVariationsA->pWord->GetKnown())
            break;
        ++highestKnown;
        ++pVariationsA;
    }
    return (unsigned int)(highestKnown - 1);
}
}   // namespace f4m_140558940

// @f4 0x1405589c0
// TESShout::GetHighestVariation   tesshout.cpp:207
namespace f4m_1405589d0 {
struct Entry
{
    void* unknown000;
    void* unknown008;
    uint8_t unknown010[8];
};

struct Object
{
    uint8_t unknown000[0x68];
    Entry entries[3];
};

int TESShout_GetHighestVariation(Object* object)
{
    for (int index = 2; index >= 0; --index)
    {
        Entry* entry = &object->entries[index];
        if (entry->unknown000 && entry->unknown008)
        {
            return index;
        }
    }
    return 0;
}
}   // namespace f4m_1405589d0

// @f4 0x140558a00
// TESShout::GetLowestVariation   tesshout.cpp:226
namespace f4m_140558a10 {
struct Entry
{
    void*   m_pField0;
    void*   m_pField8;
    uint8_t m_auGap10[8];
};

struct Self
{
    uint8_t m_auGap00[0x68];
    Entry   m_kEntries[3];
};

int TESShout_GetLowestVariation(Self* self)
{
    int count = 0;
    for (int i = 0; i < 3; ++i)
    {
        Entry* p = &self->m_kEntries[i];
        if (p->m_pField0 && p->m_pField8)
            break;
        ++count;
    }
    return count;
}
}   // namespace f4m_140558a10

// @f4 0x140558a40
// TESShout::GetKnown   tesshout.cpp:238
namespace f4m_140558a50 {
// Minimal view of TESWordOfPower/TESForm; only the flag byte is needed.
// iFormFlags sits at +0x10; byte 2 of it is the "known" bit. (src: PDB 1.10.155)
struct WordFlagView
{
    char pad[0x12];
    unsigned char knownFlag : 1;  // BYTE2 of TESForm::iFormFlags
    unsigned char : 7;
};

// src: PDB 1.10.155 - TESShout::Variation
struct TESShoutVariation
{
    WordFlagView* pWord;  // +0x00
    void* pSpell;         // +0x08
    float fRecoveryTime;  // +0x10
};  // size 0x18

struct TESShoutView
{
    char pad[0x68];
    TESShoutVariation pVariationsA[3];  // +0x68
};

// TESShout::GetKnown  // src: PDB 1.10.155
bool GetKnown(TESShoutView* self)
{
    unsigned int index = 0;
    TESShoutVariation* current = self->pVariationsA;
    do
    {
        if (current->pWord != nullptr)
        {
            WordFlagView* word = self->pVariationsA[index].pWord;
            return word->knownFlag;
        }
        ++index;
        ++current;
    } while (index < 3);
    return false;
}
}   // namespace f4m_140558a50

// @f4 0x140558a70
// TESShout::BuildWordDisplayString   tesshout.cpp:294
namespace f4m_140558a80 {
class BGSLocalizedString
{
public:
    // src: PC_PDB_2019 0x1401b2e10
    const char* QString() const;

    uint64_t data;
};

class TESForm
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual bool Unk1B();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
};

class TESWordOfPower : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    BGSLocalizedString fullName;
};

class TESShout
{
public:
    struct Variation
    {
        TESWordOfPower* word;
        uint64_t unk08;
        uint64_t unk10;
    };

    bool BuildWordDisplayString(char* buffer, uint32_t bufferSize);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    Variation variations[3];
};

// src: PC_PDB_2019 0x140558a80
bool TESShout::BuildWordDisplayString(char* buffer, uint32_t bufferSize)
{
    bool result = false;
    bool needSeparator = false;
    buffer[0] = 0;

    int wordCount = 0;
    for (int64_t i = 0; i < 3; ++i)
    {
        TESWordOfPower* word = variations[i].word;
        if (word && !word->Unk1B())
            break;
        ++wordCount;
    }

    for (int i = 0; i <= wordCount - 1; ++i)
    {
        if (needSeparator)
            strcat_s(buffer, bufferSize, " ");
        TESWordOfPower* word = variations[i].word;
        if (word)
        {
            const char* name = word->fullName.QString();
            if (name)
            {
                strcat_s(buffer, bufferSize, name);
                needSeparator = true;
                result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140558a80

// @f4 0x140558bc0
// TESShout::GetEquipSlot   tesshout.cpp:258
namespace f4m_140558bd0 {
// TESShout_GetEquipSlot: the pointer at +0xA0 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140558bd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    void*    value;  // A0
};

Inner_140558bd0* BSTSingletonImplicit_QInstance();

void* TESShout_GetEquipSlot()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140558bd0

// @f4 0x140558c70
// TESShout::Rumble   tesshout.cpp:348
namespace f4m_140558c80 {
namespace Rumble
{
    enum RUMBLE_TYPE
    {
        RUMBLE_TYPE_LIGHT = 0,
        RUMBLE_TYPE_HEAVY = 1,
        RUMBLE_TYPE_COUNT
    };

    void AddDiscreteRumble(RUMBLE_TYPE eType, float afStrength, float afDuration);
}

struct TESShout
{
    enum VariationID
    {
        VARIATION_IDLE = 0,
        VARIATION_ETERNAL = 1,
        VARIATION_BLOOD = 2
    };

    // src: PC_PDB_2019 0x140558c80
    static void Rumble(VariationID aeVariation);
};

extern "C" const float DAT_1437113a8;
extern "C" const float DAT_1437113c0;
extern "C" const float DAT_143711438;
extern "C" const float DAT_143711450;

extern "C" const float DAT_1437113d8;
extern "C" const float DAT_1437113f0;
extern "C" const float DAT_143711468;
extern "C" const float DAT_143711480;

extern "C" const float DAT_143711408;
extern "C" const float DAT_143711420;
extern "C" const float DAT_143711498;
extern "C" const float DAT_1437114b0;

void TESShout::Rumble(VariationID aeVariation)
{
    float fStrength = 0.0f;
    float fDuration = 0.0f;
    float fStrength2 = 0.0f;
    float fDuration2 = 0.0f;

    switch (aeVariation)
    {
    case VARIATION_IDLE:
        fStrength = DAT_1437113a8;
        fDuration = DAT_1437113c0;
        fStrength2 = DAT_143711438;
        fDuration2 = DAT_143711450;
        break;
    case VARIATION_ETERNAL:
        fStrength = DAT_1437113d8;
        fDuration = DAT_1437113f0;
        fStrength2 = DAT_143711468;
        fDuration2 = DAT_143711480;
        break;
    case VARIATION_BLOOD:
        fStrength = DAT_143711408;
        fDuration = DAT_143711420;
        fStrength2 = DAT_143711498;
        fDuration2 = DAT_1437114b0;
        break;
    }

    fStrength = (fStrength > 1.0f) ? 1.0f : ((0.0f <= fStrength) ? fStrength : 0.0f);
    fStrength2 = (fStrength2 > 1.0f) ? 1.0f : ((0.0f <= fStrength2) ? fStrength2 : 0.0f);

    if (fStrength > 0.0f && fDuration > 0.0f)
        Rumble::AddDiscreteRumble(Rumble::RUMBLE_TYPE_LIGHT, fStrength, fDuration);

    if (fStrength2 > 0.0f && fDuration2 > 0.0f)
        Rumble::AddDiscreteRumble(Rumble::RUMBLE_TYPE_HEAVY, fStrength2, fDuration2);
}
}   // namespace f4m_140558c80

// @f4 0x140558d80
// TESShout::GetWordText   tesshout.cpp:276
namespace f4m_140558d90 {
// A reference-counted localized string (the word text storage).
// src: PC_PDB_2019 (BSFixedStringCS / detail::BSFixedString<char,0>)
class BSFixedStringCS {
public:
    const char* m_pData;   // +0x00
};

// One localized shout word.  src: reasoned layout (the text at +0x30)
struct TESShoutWord {
    uint8_t m_pad000[0x30];
    BSFixedStringCS m_text;   // +0x30
};

// One variation slot: a pointer to the word record (24-byte stride).
// src: reasoned layout
struct Variation {
    TESShoutWord* pWord;      // +0x00
    uint8_t m_pad008[16];
};

// src: PC_PDB_2019 0x140558d90 (TESShout)
class TESShout {
public:
    enum VariationID {
        kVariation0 = 0
    };

    const char* GetWordText(VariationID aeVariation, unsigned int* apStringLength) const;

    uint8_t m_pad000[0x68];
    Variation pVariationsA[3];   // +0x68
};

// Localized length / text after the <ID=…> marker.
// src: traced callees 0x1401b2eb0 / 0x1401b2e10
extern "C" unsigned int BGSLocalizedString_QLength(const BSFixedStringCS* apString);
extern "C" const char* BGSLocalizedString_QString(const BSFixedStringCS* apString);

// Returns the word's text, optionally reporting its length.
//
// The positive guard is load-bearing: `if (pWord) { …; return tailcall; }
// return 0;` lays the null return out at the end (a cold `xor eax,eax`
// block), which is the game's `test rcx,rcx; je <zero-block>` layout.
const char* TESShout::GetWordText(VariationID aeVariation, unsigned int* apStringLength) const
{
    const Variation& var = pVariationsA[aeVariation];
    if (var.pWord)
    {
        if (apStringLength)
            *apStringLength = BGSLocalizedString_QLength(&var.pWord->m_text);

        return BGSLocalizedString_QString(&var.pWord->m_text);
    }
    return 0;
}
}   // namespace f4m_140558d90

// @f4 0x140559220
// BGSEquipSlot::ForEachBaseSlot<<lambda_3f69ae31f846c510b9e039646cdb9ee4>,<lambda_b926c90466c9cc050ddaa5cd18f7e590> >   bgsequipslot.h:126
namespace f4m_140559230 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140559230

// @f4 0x1405592f0
// TESFile::GetChunkDataStructStream<TESShout::Variation>   tesfile.h:638
namespace f4m_140559300 {
// A record's raw bytes are slurped into a scratch buffer first, so the loader can
// pick the fields it knows out of the front of the record and still let the buffer
// release consume whatever the record actually held.

struct RecordStream
{
    uint8_t pad000[0x2b0];
    uint16_t field2b0;
    uint8_t pad2B2[0x6];
    uint32_t field2b8;
};

struct ScratchBuffer
{
    uint8_t* buffer;
    uint32_t size;
    uint8_t* pos;
    uint16_t field18;
};

struct RecordEntry
{
    uint64_t field00;
    uint64_t field08;
    uint8_t field10[4];
    uint8_t pad14[4];
};

extern "C" {
void BSStreamer_ScrapAllocator_Allocate(ScratchBuffer* self);
void BSStreamer_ScrapAllocator_Free(ScratchBuffer* self);
bool TESFile_GetChunkData(RecordStream* stream, void* dest, uint32_t size);
}

static inline void ReadBytes(ScratchBuffer& self, void* dest, uint32_t size)
{
    uint8_t* out = static_cast<uint8_t*>(dest);
    for (uint32_t i = 0; i < size; ++i)
        out[i] = *self.pos++;
}

bool TESFile_GetChunkDataStructStream(RecordStream* stream, RecordEntry* entry)
{
    ScratchBuffer scratch;
    scratch.size = stream->field2b8;
    BSStreamer_ScrapAllocator_Allocate(&scratch);
    scratch.pos = scratch.buffer;
    scratch.field18 = stream->field2b0;

    bool result = TESFile_GetChunkData(stream, scratch.pos, scratch.size);
    if (result)
    {
        uint32_t first = 0;
        uint32_t second = 0;
        ReadBytes(scratch, &first, 4);
        ReadBytes(scratch, &second, 4);
        ReadBytes(scratch, entry->field10, 4);
        entry->field00 = first;
        entry->field08 = second;
    }

    BSStreamer_ScrapAllocator_Free(&scratch);
    return result;
}
}   // namespace f4m_140559300

// @f4 0x1429d29a0
// `anonymous namespace'::`dynamic initializer for 'sShoutFactory''   tesshout.cpp:58
namespace f4m_1429d29b0 {
extern void* sShoutFactory_f;
extern void* DAT_142cb1608[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sShoutFactory();
int atexit_f(void (*apFunc)());

void init_sShoutFactory()
{
	IFormFactory_RegisterFormFactory(0x7b, &sShoutFactory_f);
	sShoutFactory_f = DAT_142cb1608;
	atexit_f(destroy_sShoutFactory);
}
}   // namespace f4m_1429d29b0
