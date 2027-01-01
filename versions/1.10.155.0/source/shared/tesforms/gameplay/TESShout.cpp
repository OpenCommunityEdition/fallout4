#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x1405583b0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1405583c0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1405583c0

// @f4 0x140558410
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140558420 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140558420;

class Checker_140558420 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140558420* a_item);  // 20
};

struct Callback_140558420 {
    bool*              result;   // 00
    Checker_140558420* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140558420* a_item);
};

uint32_t Callback_140558420::lambda_8070c6ed_op_call(void* a_key, Item_140558420* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140558420

// @f4 0x140558530
// TESShout::~TESShout   tesshout.cpp:69
namespace f4m_140558540 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int8_t pad8[24u];
    void* __restrict m20; // +0x20
    char m28; // +0x28
    uint8_t pad29[0x7];
    bool m30; // +0x30
    uint8_t pad31[0xf];
    void* m40; // +0x40
    char pad48[0x8];
    void* m50; // +0x50
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4bf38[];
extern bool DAT_142cb1078[];
extern unsigned char DAT_142cb12d8[];
extern unsigned char DAT_142cb1328[];
void BGSMenuDisplayObject_dtor(Object2*);
void TESForm_dtor(void*);
void BSFixedStringCS_dtor(void*);

void TESShout_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142cb1078;
    (&apArg1->m20)[0] = DAT_142cb12d8;
    Object2* sub = (Object2*)&apArg1->m30;
    apArg1->m50 = DAT_142c4bf38;
    sub->m0 = DAT_142cb1328;
    apArg1->m40 = DAT_142c4bf38;
    BGSMenuDisplayObject_dtor(sub);
    BSFixedStringCS_dtor(&apArg1->m28);
    apArg1->m20 = DAT_142c4bf38;
    TESForm_dtor(apArg1);
}
}   // namespace f4m_140558540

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

// @f4 0x140558be0
// TESShout::SetEquipSlot   tesshout.cpp:265
namespace f4m_140558bf0 {
// src: RTTI .?AVTESShout@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESShout {
public:
    virtual void TESShout_SetEquipSlot();  // vtable slot 8
};

// Does nothing in this class.
void TESShout::TESShout_SetEquipSlot()
{
}
}   // namespace f4m_140558bf0

// @f4 0x140558bf0
// TESShout::Preload   tesshout.cpp:331
namespace f4m_140558c00 {
uint64_t MagicItem_Preload(uint64_t);

void TESShout_Preload(uint64_t arg1)
{
    uint64_t loopValue1 = arg1 + 0x70;
    uint64_t loopValue2 = static_cast<uint64_t>(3);
    for (;;) {
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value191 == 0)) {
            MagicItem_Preload(value191);
        }
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
        if (!(loopValue2 != 0)) {
            break;
        }
    }
}
}   // namespace f4m_140558c00

// @f4 0x140558c30
// TESShout::Unload   tesshout.cpp:339
namespace f4m_140558c40 {
uint64_t MagicItem_Unload(uint64_t, uint8_t);

void TESShout_Unload(uint64_t arg1)
{
    uint64_t loopValue1 = arg1 + 0x70;
    uint64_t loopValue2 = static_cast<uint64_t>(3);
    for (;;) {
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value191 == 0)) {
            MagicItem_Unload(value191, 1);
        }
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
        if (!(loopValue2 != 0)) {
            break;
        }
    }
}
}   // namespace f4m_140558c40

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

// @f4 0x140558f00
// <lambda_8eecd80f313ab73355509907223177a8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140558f10 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8eecd80f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140558f10

// @f4 0x140558f80
// <lambda_21ca8bef2159a9107c4389ee880c96a5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140558f90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_21ca8bef_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140558f90

// @f4 0x140559010
// <lambda_641f8fb81cf3291af508b6e1f01aa6e5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140559020 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_641f8fb8_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140559020

// @f4 0x140559030
// <lambda_641f8fb81cf3291af508b6e1f01aa6e5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140559040 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_641f8fb8(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140559040

// @f4 0x140559060
// <lambda_dd80361e8733434065c9e17ff5366f2a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140559070 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_dd80361e_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140559070

// @f4 0x1405590b0
// <lambda_dd80361e8733434065c9e17ff5366f2a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405590c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dd80361e(ManagedObject* const& object)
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
}   // namespace f4m_1405590c0

// @f4 0x1405591a0
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_30eb5cf8bee3516f2b67f6838144e972> >   bstarray.h:712
namespace f4m_1405591b0 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405591b0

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

// @f4 0x140559420
// ConcreteFormFactory<TESShout,123>::ConcreteFormFactory<TESShout,123>   tesform.h:206
namespace f4m_140559430 {
class TESForm;
class TESShout;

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
ConcreteFormFactory<TESShout, 123>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(123, this);
}
}   // namespace f4m_140559430

// @f4 0x140559550
// ConcreteFormFactory<TESShout,123>::`scalar deleting destructor'
namespace f4m_140559560 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESShout (form type 0x7b).
struct TESShoutFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb15b8; // ConcreteFormFactory<TESShout, 123> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESShoutFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESShout,123> (scalar deleting destructor)
TESShoutFormFactory* TESShoutFormFactory_DeletingDestructor(TESShoutFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb15b8;
    IFormFactory_UnregisterFormFactory(0x7b);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_140559560

// @f4 0x1405595c0
// ConcreteObjectFormFactory<TESShout,123,79,9>::`scalar deleting destructor'
namespace f4m_1405595d0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESShout (form type 0x7b).
struct TESShoutFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb15b8; // ConcreteFormFactory<TESShout, 123> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESShoutFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<TESShout, 123, 79, 9> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
TESShoutFormFactory* ConcreteObjectFormFactory_TESShout_ScalarDeletingDestructor(TESShoutFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb15b8;
    IFormFactory_UnregisterFormFactory(0x7b);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1405595d0

// @f4 0x140559630
// TESShout::`scalar deleting destructor'
namespace f4m_140559640 {
extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;

// Prepares the memory manager before its first use.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);

// The vtables the shout's subobjects point at.  src: RTTI
extern "C" char DAT_142cb1078[];  // ??_7TESShout@@6B@
extern "C" char DAT_142cb12d8[];  // ??_7TESShout@@6BTESFullName@@@
extern "C" char DAT_142cb1328[];  // ??_7TESShout@@6BBGSMenuDisplayObject@@@
extern "C" char DAT_142c4bf38[];  // ??_7BaseFormComponent@@6B@

// Destroys the menu-display part.  src: reasoned name
extern "C" void BGSMenuDisplayObject_dtor(void* part);

// Destroys the component at 0x28.  src: reasoned name
extern "C" void BSFixedStringCS_dtor(void* part);

// Destroys the form part.  src: RTTI (TESForm)
extern "C" void TESForm_dtor(void* self);

// A shout form with the four component subobjects this destructor touches.
// src: RTTI (TESShout)
struct TESShout {
    void** vtable;        // +0x00
    char pad08[0x18];
    void** fullNameVtbl;  // +0x20
    void* component28;    // +0x28
    void** menuVtbl;      // +0x30
    char pad38[8];
    void** component40;   // +0x40
    char pad48[8];
    void** component50;   // +0x50
};

// Destroys the shout and frees its storage when the deleting flag is set.
// src: RTTI (TESShout scalar deleting destructor)
void* TESShout_scalar_deleting_destructor(TESShout* self, unsigned int flags)
{
    self->vtable = reinterpret_cast<void**>(DAT_142cb1078);
    self->fullNameVtbl = reinterpret_cast<void**>(DAT_142cb12d8);
    self->menuVtbl = reinterpret_cast<void**>(DAT_142cb1328);
    self->component50 = reinterpret_cast<void**>(DAT_142c4bf38);
    self->component40 = reinterpret_cast<void**>(DAT_142c4bf38);

    BGSMenuDisplayObject_dtor(&self->menuVtbl);
    BSFixedStringCS_dtor(&self->component28);
    self->fullNameVtbl = reinterpret_cast<void**>(DAT_142c4bf38);

    TESForm_dtor(self);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_140559640

// @f4 0x1405596e0
// ConcreteFormFactory<TESShout,123>::Create   tesform.h:210
namespace f4m_1405596f0 {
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

// TESShout: a form class (0xB0 bytes).
class TESShout {
public:
    // TESShout::TESShout  // src: modding community (Buffout 4 PDB)
    TESForm* TESShout_ctor();
};

// ConcreteFormFactory<TESShout, 123>: makes the forms of type 123.
class TESShoutFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new TESShout.
TESForm* TESShoutFormFactory::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0xB0, 0, false);  // sizeof(TESShout)
    if (memory) {
        return static_cast<TESShout*>(memory)->TESShout_ctor();
    }
    return nullptr;
}
}   // namespace f4m_1405596f0

// @f4 0x140559730
// ConcreteFormFactory<TESShout,123>::GetFormID   tesform.h:219
namespace f4m_140559740 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESShout;

const ENUM_FORM_ID kSHOU = static_cast<ENUM_FORM_ID>(0x7B);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESShout, kSHOU>*)
{
    return kSHOU;
}
}   // namespace f4m_140559740

// @f4 0x140559740
// ConcreteFormFactory<TESShout,123>::GetFormName   tesform.h:215
namespace f4m_140559750 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140559750

// @f4 0x140559750
// ConcreteObjectFormFactory<TESShout,123,79,9>::GetObjectCategory   tesform.h:235
namespace f4m_140559760 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESShout;

const OBJECT_CATEGORY_TYPE kTESShoutObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(9);
typedef ConcreteObjectFormFactory<
    TESShout, static_cast<ENUM_FORM_ID>(0x7B),
    static_cast<OBJECT_TYPE>(79), kTESShoutObjectCategory> TESShoutObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESShoutObjectFactory*)
{
    return kTESShoutObjectCategory;
}
}   // namespace f4m_140559760

// @f4 0x140559760
// ConcreteObjectFormFactory<TESShout,123,79,9>::GetObjectName   tesform.h:233
namespace f4m_140559770 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140559770

// @f4 0x140559770
// ConcreteObjectFormFactory<TESShout,123,79,9>::GetObjectType   tesform.h:234
namespace f4m_140559780 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESShout;

const OBJECT_TYPE kTESShoutObjectType = static_cast<OBJECT_TYPE>(79);
typedef ConcreteObjectFormFactory<
    TESShout, static_cast<ENUM_FORM_ID>(0x7B),
    kTESShoutObjectType, static_cast<OBJECT_CATEGORY_TYPE>(9)> TESShoutObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESShoutObjectFactory*)
{
    return kTESShoutObjectType;
}
}   // namespace f4m_140559780

// @f4 0x140559780
// TESWordOfPower::GetTranslation   teswordofpower.h:51
namespace f4m_140559790 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BGSLocalizedString_QString(void*);

void TESWordOfPower_GetTranslation(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m30);
}
}   // namespace f4m_140559790

// @f4 0x140559790
// TESWordOfPower::GetTranslationLength   teswordofpower.h:52
namespace f4m_1405597a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

extern "C" uint32_t BGSLocalizedString_QLength(void*);

void TESWordOfPower_GetTranslationLength(Object* apArg1)
{
    BGSLocalizedString_QLength(&apArg1->m30);
}
}   // namespace f4m_1405597a0

// @f4 0x1405597a0
// TESForm::GetUnlocked   tesform.h:492
namespace f4m_1405597b0 {
struct Record_1405597b0
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    bool flag : 1;
};
bool TESForm_GetUnlocked(const Record_1405597b0* record)
{
    return record->flag;
}
}   // namespace f4m_1405597b0

// @f4 0x1405597b0
// TESShout::Variation::IsValid   tesshout.h:172
namespace f4m_1405597c0 {
// True when both pointers of the pair are set.

struct PointerPair
{
	bool TESShout_Variation_IsValid() const;

	void* first;   // 00
	void* second;  // 08
};

bool PointerPair::TESShout_Variation_IsValid() const
{
	return first && second;
}
}   // namespace f4m_1405597c0

// @f4 0x1405597d0
// TESShout::QSpell   tesshout.h:124
namespace f4m_1405597e0 {
// src: reasoned - reads a 64-bit slot from records spaced three slots apart after fourteen leading slots.
unsigned __int64 GetStridedRecordValue(const unsigned __int64* values, int index)
{
    return values[static_cast<__int64>(index) * 3 + 14];
}
}   // namespace f4m_1405597e0

// @f4 0x1429d2440
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d2450 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429d2450

// @f4 0x1429d2450
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d2460 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d2460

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

// @f4 0x142b6cc30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6cc40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b6cc40

// @f4 0x142b6cc40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6cc50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b6cc50
