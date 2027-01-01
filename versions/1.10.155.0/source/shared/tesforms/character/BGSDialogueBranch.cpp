#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdarg.h>

// @f4 0x1405601e0
// BGSDialogueBranch::BGSDialogueBranch   bgsdialoguebranch.cpp:28
namespace f4m_1405601f0 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
};
extern void* DAT_142cb2a08[];
void TESForm_ctor(Object* apThis);

Object* BGSDialogueBranch_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = DAT_142cb2a08;
	apThis->u1a = 0x77;
	apThis->u38 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u20 = 1;
	return apThis;
}
}   // namespace f4m_1405601f0

// @f4 0x140560220
// BGSDialogueBranch::~BGSDialogueBranch   bgsdialoguebranch.cpp:38
namespace f4m_140560230 {
class DispatchInterface140560230_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t TESForm_dtor(uint64_t);
uint64_t TESQuest_RemoveBranch(uint64_t, uint32_t, uint64_t);

extern unsigned char DAT_142cb2a08[];

uint64_t BGSDialogueBranch_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb2a08);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value191 == 0)) {
        const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        TESQuest_RemoveBranch(value191, value281, arg1);
    }
    reinterpret_cast<DispatchInterface140560230_2d*>(arg1)->Invoke();
    return TESForm_dtor(arg1);
}
}   // namespace f4m_140560230

// @f4 0x140560270
// BGSDialogueBranch::InitializeData   bgsdialoguebranch.cpp:47
namespace f4m_140560280 {
// Sets a dialogue branch form's data to its defaults: flags 1, no quest, no starting topic.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class TESQuest;
class TESTopic;

// src: RTTI (BGSDialogueBranch)
class BGSDialogueBranch
{
public:
    void BGSDialogueBranch_InitializeData();

    unsigned char unknown000[0x20];
    uint32_t flags;
    unsigned char unknown024[0x4];
    TESQuest* quest;
    TESTopic* startingTopic;
};

void BGSDialogueBranch::BGSDialogueBranch_InitializeData()
{
    flags = 1;
    quest = 0;
    startingTopic = 0;
}
}   // namespace f4m_140560280

// @f4 0x140560290
// BGSDialogueBranch::ClearData   bgsdialoguebranch.cpp:55
namespace f4m_1405602a0 {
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


void BGSDialogueBranch_ClearData(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s7();
    return;
}
}   // namespace f4m_1405602a0

// @f4 0x1405602a0
// BGSDialogueBranch::Load   bgsdialoguebranch.cpp:61
namespace f4m_1405602b0 {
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
    CHUNK_QNAM = 0x4D414E51,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_TNAM = 0x4D414E54,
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
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, uint32_t alignment);       // constructor: allocates the buffer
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
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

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

class TESQuest : public TESForm
{
};

class TESTopic;

class BGSDialogueBranch : public TESForm
{
public:
    bool Load(TESFile* file);

    uint32_t m_flags;           // 20
    TESQuest* m_quest;          // 28
    TESTopic* m_startingTopic;  // 30
    uint32_t m_type;            // 38
};

// src: RTTI (BGSDialogueBranch vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSDialogueBranch::Load(TESFile* file)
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
        case CHUNK_DNAM:
            file->TESFile_GetChunkData(&m_flags, 4);
            break;
        case CHUNK_QNAM: {
            uint32_t formID;
            file->TESFile_GetChunkData(&formID, 4);
            m_quest = (TESQuest*)(uintptr_t)formID;
            formID = (uint32_t)(uintptr_t)m_quest;
            if (formID) {
                AddCompileIndex(formID, GetFile(-1));
                m_quest = dynamic_cast<TESQuest*>(TESForm_GetFormByNumericID(formID));
            }
            break;
        }
        case CHUNK_SNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_startingTopic = (TESTopic*)(uintptr_t)formID;
            break;
        }
        case CHUNK_TNAM: {
            uint32_t type = 0;
            file->TESFile_GetChunkData(&type, 4);
            m_type = type;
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
}   // namespace f4m_1405602b0

// @f4 0x140560590
// BGSDialogueBranch::InitItemImpl   bgsdialoguebranch.cpp:123
namespace f4m_1405605a0 {
class TESFile;

// src: RTTI — TESForm declares the two helpers this branch calls.
class TESForm {
public:
    TESFile* GetFile(int a);
    static void AddCompileIndex(uint32_t& a, TESFile* b);

    uint8_t unk00[0x10];
};

// src: RTTI — BGSDialogueBranch, virtual function slot 22.
struct BGSDialogueBranch : TESForm {
    uint32_t flags;
    uint8_t unk14[0x1c];
    uint64_t formOrIndex;
};

void* TESForm_GetFormByNumericID(uint32_t a);
void TESForm_SetInitialized(BGSDialogueBranch* a, bool b);

void BGSDialogueBranch_InitItemImpl(BGSDialogueBranch* self)
{
    if (((uint8_t)(self->flags >> 3) & 1) != 0)
        return;

    uint32_t index = (uint32_t)self->formOrIndex;
    TESFile* file = self->GetFile(-1);
    TESForm::AddCompileIndex(index, file);
    self->formOrIndex = 0;
    void* form = TESForm_GetFormByNumericID(index);
    if (form && ((uint8_t*)form)[0x1a] == 0x4e) {
        self->formOrIndex = (uint64_t)form;
        TESForm_SetInitialized(self, true);
    } else {
        self->formOrIndex = 0;
        TESForm_SetInitialized(self, true);
    }
}
}   // namespace f4m_1405605a0

// @f4 0x140560610
// BGSDialogueBranch::SetAltered   bgsdialoguebranch.cpp:209
namespace f4m_140560620 {
struct Quest;
struct Topic;
typedef void (*TopicStateSetter)(Topic*, bool);

struct Topic {
    const void* const* dispatch;
};

struct BGSDialogueBranch {
    const void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t fileIndex;
    uint8_t formType;
    Quest* quest;
    Topic* startingTopic;

    void BGSDialogueBranch_SetAltered(bool enabled);
};

void TESForm_SetAltered(BGSDialogueBranch* branch, bool enabled);

void BGSDialogueBranch::BGSDialogueBranch_SetAltered(bool enabled)
{
    const uint32_t flags = formFlags;
    const bool isTemporary = (flags >> 14) & 1;
    if (!isTemporary && enabled) {
        const bool initialized = (flags >> 3) & 1;
        if (initialized && startingTopic) {
            Topic* topic = startingTopic;
            const size_t stateSetterSlot = 41;
            reinterpret_cast<TopicStateSetter>(topic->dispatch[stateSetterSlot])(topic, true);
        }
    }
    TESForm_SetAltered(this, enabled);
}
}   // namespace f4m_140560620

// @f4 0x140560670
// BGSDialogueBranch::BelongsInGroup   bgsdialoguebranch.cpp:231
namespace f4m_140560680 {
// addr: 0x140560680
// src: public PC_PDB_2019 0x140560680 BGSDialogueBranch::BelongsInGroup

struct GroupForm_140560680
{
    unsigned int form;
    unsigned int length;
    unsigned int label;
    unsigned int groupType;
};

struct Quest_140560680
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual bool BelongsInGroup(GroupForm_140560680* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

struct Branch_140560680
{
    char pad00[0x20];
    unsigned int uiFlags;
    char pad24[4];
    Quest_140560680* pQuest;
};

extern unsigned int DAT_1436d6810;
extern unsigned int DAT_1436d7308;

bool TESForm_FormIDMatchesWithoutIndex(const Quest_140560680* apForm, unsigned int aiFormID);

bool BGSDialogueBranch_BelongsInGroup(Branch_140560680* self, GroupForm_140560680* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;
    if (apGroupFORM && apGroupFORM->form == DAT_1436d6810)
    {
        Quest_140560680* quest = self->pQuest;
        if (quest)
        {
            if (abAllowParentGroups)
                result = quest->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!result)
            {
                if (apGroupFORM->groupType == 10 && TESForm_FormIDMatchesWithoutIndex(quest, apGroupFORM->label))
                    result = true;
                else if (apGroupFORM->groupType == 0 && apGroupFORM->label == DAT_1436d7308)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140560680

// @f4 0x140560740
// BGSDialogueBranch::CreateGroupData   bgsdialoguebranch.cpp:299
namespace f4m_140560750 {
// Fills a group header for the form's quest when there is a header, a top-level quest group as the parent, and a quest: group type 10 labelled with the quest's form ID. Without that, only the header's record code is cleared.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// FORM after CommonLibF4 TESFile.h.
struct FORM
{
    uint32_t form;             // 00
    uint32_t length;           // 04
    uint32_t flags;            // 08
    uint32_t formID;           // 0C
    uint32_t versionControl;   // 10
    uint16_t formVersion;      // 14
    uint16_t vcVersion;        // 16
};

// FORM_GROUP (CommonLibF4 TESFile.h names the type only); its fields are named by their offset.
struct FORM_GROUP
{
    unsigned char unknown00[0x8];
    uint32_t unknown08;   // 08
    uint32_t unknown0C;   // 0C
};

// One entry of the game's table of form types; the record code is named in our own words.
struct FormTypeEntry
{
    uint32_t recordCode;   // 00
    unsigned char unknown04[0x14];
};

extern FormTypeEntry DAT_1436d67e0[];   // the form type table

// src: RTTI (TESForm); formID after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0xC];
    uint32_t formID;   // 014
    unsigned char unknown018[0x8];
};

// src: RTTI (TESQuest)
class TESQuest : public TESForm
{
};

// src: RTTI (BGSDialogueBranch); quest after CommonLibF4 TESForms.h
class BGSDialogueBranch : public TESForm
{
public:
    void BGSDialogueBranch_CreateGroupData(FORM* header, FORM_GROUP* group);   // CreateGroupData

    unsigned char unknown020[0x8];
    TESQuest* quest;   // 028
};

void BGSDialogueBranch::BGSDialogueBranch_CreateGroupData(FORM* header, FORM_GROUP* group)
{
    if (header)
    {
        header->form = 0;
        if (group)
        {
            TESQuest* owner = quest;
            if (owner && group->unknown0C == 0 && group->unknown08 == DAT_1436d67e0[0x50].recordCode)
            {
                header->form = DAT_1436d67e0[2].recordCode;
                header->formID = 10;
                header->flags = owner->formID;
                header->length = 0;
                header->versionControl = 0;
            }
        }
    }
}
}   // namespace f4m_140560750

// @f4 0x140560790
// BGSDialogueBranch::GetContainsDialogueOfSubtype   bgsdialoguebranch.cpp:188
namespace f4m_1405607a0 {
struct IndexedEntry1405607a0 {
    uint8_t unk00[0x32];
    uint16_t index; // 32
};

struct IndexedEntryArray1405607a0 {
    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

class IndexedEntryOwner1405607a0 {
public:
    bool HasEntryWithIndex(uint32_t index);

    uint8_t unk00[0x28];
    void* source; // 28
};

IndexedEntryArray1405607a0* TESQuest_GetTopicArray(void* source, void* filter, IndexedEntryOwner1405607a0* owner);

// src: reasoned name (searches the owner's entry list for an entry with the given index)
bool IndexedEntryOwner1405607a0::HasEntryWithIndex(uint32_t index)
{
    bool found = false;
    IndexedEntryArray1405607a0* entries = TESQuest_GetTopicArray(source, 0, this);
    if (entries) {
        for (uint32_t i = 0; !found; ++i) {
            if (i >= entries->base.size)
                break;
            if (static_cast<IndexedEntry1405607a0**>(entries->allocator.data)[i]->index == index)
                found = true;
        }
    }
    return found;
}
}   // namespace f4m_1405607a0

// @f4 0x140560800
// BGSDialogueBranch::SetQuest   bgsdialoguebranch.cpp:152
namespace f4m_140560810 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x14];
	unsigned __int64 u28;
	char pad30[0x8];
	unsigned int u38;
};

void TESQuest_RemoveBranch(unsigned __int64, unsigned int, Object*);
void TESQuest_AddBranch(unsigned __int64, unsigned int, Object*);

void BGSDialogueBranch_SetQuest(Object* apThis, unsigned __int64 auiArg1)
{
	if (!((unsigned char)(apThis->u10 >> 0xe) & 1))
	{
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	TESQuest_RemoveBranch(v0, apThis->u38, apThis);
	}
	}
	unsigned int v1 = apThis->u10;
	apThis->u28 = auiArg1;
	if (!((unsigned char)(v1 >> 0xe) & 1))
	{
	if (auiArg1)
	{
	TESQuest_AddBranch(auiArg1, apThis->u38, apThis);
	}
	}
}
}   // namespace f4m_140560810

// @f4 0x140560860
// BGSDialogueBranch::SetStartingTopic   bgsdialoguebranch.cpp:168
namespace f4m_140560870 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void BGSDialogueBranch_SetStartingTopic(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace f4m_140560870

// @f4 0x140560870
// <lambda_782ae04ca8c39eb397bbfb2bfe4c8d1e>::operator()   bgsbasealias.h:166
namespace f4m_140560880 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_782ae04c_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140560880

// @f4 0x1405608a0
// <lambda_782ae04ca8c39eb397bbfb2bfe4c8d1e>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1405608b0 {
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
int lambda_782ae04c(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405608b0

// @f4 0x1405608e0
// <lambda_4500315457e197e3996df523e6a4eb67>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405608f0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_45003154_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405608f0

// @f4 0x140560970
// <lambda_48daa3abec5d7847cd964f046837d4b1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140560980 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_48daa3ab_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140560980

// @f4 0x140560990
// <lambda_48daa3abec5d7847cd964f046837d4b1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405609a0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_48daa3ab(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405609a0

// @f4 0x1405609c0
// ConcreteFormFactory<BGSDialogueBranch,119>::ConcreteFormFactory<BGSDialogueBranch,119>   tesform.h:206
namespace f4m_1405609d0 {
class TESForm;
class BGSDialogueBranch;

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
ConcreteFormFactory<BGSDialogueBranch, 119>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(119, this);
}
}   // namespace f4m_1405609d0

// @f4 0x1405609f0
// ConcreteFormFactory<BGSDialogueBranch,119>::~ConcreteFormFactory<BGSDialogueBranch,119>   tesform.h:207
namespace f4m_140560a00 {
class TESForm;
class BGSDialogueBranch;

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
ConcreteFormFactory<BGSDialogueBranch, 119>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(119);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140560a00

// @f4 0x140560aa0
// BGSDialogueBranch::`scalar deleting destructor'
namespace f4m_140560ab0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the base class; its destructor is TESForm_dtor.
class Base_FUN_140152030
{
public:
    virtual ~Base_FUN_140152030() throw();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();

    char pad08[0x28 - 0x8];
};

void TESQuest_RemoveBranch(void* child, uint32_t id, void* owner);

// src: RTTI
class BGSDialogueBranch : public Base_FUN_140152030
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    virtual ~BGSDialogueBranch() throw()
    {
        if (child)
            TESQuest_RemoveBranch(child, id, this);
        Base_FUN_140152030* b = this;
        b->v7();
    }

    void* BGSDialogueBranch_scalar_deleting_destructor(uint32_t flags);

    void* child;        // 0x28
    char pad30[0x8];
    uint32_t id;        // 0x38
};

void* BGSDialogueBranch::BGSDialogueBranch_scalar_deleting_destructor(uint32_t flags)
{
    this->BGSDialogueBranch::~BGSDialogueBranch();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140560ab0

// @f4 0x140560b20
// ConcreteFormFactory<BGSDialogueBranch,119>::Create   tesform.h:210
namespace f4m_140560b30 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cb2a08[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);

Result1* ConcreteFormFactory_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x40, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->u1a = 0x77;
	r1->pVtable = DAT_142cb2a08;
	r1->u20 = 1;
	r1->u38 = 0;
	r1->u28 = 0;
	r1->u30 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140560b30

// @f4 0x140560ba0
// ConcreteFormFactory<BGSDialogueBranch,119>::GetFormID   tesform.h:219
namespace f4m_140560bb0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSDialogueBranch;

const ENUM_FORM_ID kDLBR = static_cast<ENUM_FORM_ID>(0x77);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSDialogueBranch, kDLBR>*)
{
    return kDLBR;
}
}   // namespace f4m_140560bb0

// @f4 0x140560bb0
// ConcreteFormFactory<BGSDialogueBranch,119>::GetFormName   tesform.h:215
namespace f4m_140560bc0 {
struct ObjectWithPointer8 {
  void *unk00;
  void *pointer8;
};

void *ConcreteFormFactory_GetFormName(ObjectWithPointer8 *object) { return object->pointer8; }
}   // namespace f4m_140560bc0

// @f4 0x140560bc0
// BGSDialogueBranch::QQuest   bgsdialoguebranch.h:103
namespace f4m_140560bd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BGSDialogueBranch_QQuest(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_140560bd0

// @f4 0x140560bd0
// BGSDialogueBranch::QType   bgsdialoguebranch.h:100
namespace f4m_140560be0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140560be0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BGSDialogueBranch_QType(Owner_140560be0* p) { return p->value; }
}   // namespace f4m_140560be0

// @f4 0x1429d2cf0
// `anonymous namespace'::`dynamic initializer for 'sDialogBranchFactory''   bgsdialoguebranch.cpp:23
namespace f4m_1429d2d00 {
extern unsigned char sDialogBranchFactory_f[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sDialogBranchFactory();

void init_sDialogBranchFactory()
{
    IFormFactory_RegisterFormFactory(0x77, sDialogBranchFactory_f);
    atexit_f(destroy_sDialogBranchFactory);
}
}   // namespace f4m_1429d2d00
