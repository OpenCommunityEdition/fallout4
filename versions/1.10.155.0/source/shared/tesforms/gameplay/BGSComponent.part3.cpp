#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1402cd330
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402cd340 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402cd340

// @f4 0x1402cd380
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402cd390 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402cd390

// @f4 0x1402cd3d0
// BGSComponent::BGSComponent   bgscomponent.cpp:47
namespace f4m_1402cd3e0 {
uint64_t TESBoundObject_ctor();
uint64_t BGSLocalizedString_ctor(uint64_t);
uint64_t TESValueForm_ctor(uint64_t);
uint64_t BGSCraftingUseSound_ctor(uint64_t);

extern unsigned char DAT_142c4c1b8[];
extern unsigned char DAT_142c6c4d8[];
extern unsigned char DAT_142c6c818[];
extern unsigned char DAT_142c6c868[];
extern unsigned char DAT_142c6c8a8[];

uint64_t BGSComponent_ctor(uint64_t arg1)
{
    TESBoundObject_ctor();
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c4c1b8);
    BGSLocalizedString_ctor(arg1 + 0x70);
    TESValueForm_ctor(arg1 + 0x78);
    BGSCraftingUseSound_ctor(arg1 + 0x88);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6c4d8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 8;
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c6c818);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = reinterpret_cast<uintptr_t>(DAT_142c6c868);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = reinterpret_cast<uintptr_t>(DAT_142c6c8a8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0xa0) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_1402cd3e0

// @f4 0x1402cd470
// BGSComponent::InitializeData   bgscomponent.cpp:54
namespace f4m_1402cd480 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields98AndA0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 152) = 0;
    *reinterpret_cast<uint64_t*>(fields + 160) = 0;
}
}   // namespace f4m_1402cd480

// @f4 0x1402cd490
// BGSComponent::Load   bgscomponent.cpp:61
namespace f4m_1402cd4a0 {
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
    CHUNK_CUSD = 0x44535543,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_GNAM = 0x4D414E47,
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
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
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

class BGSSoundDescriptorForm;
class TESObjectMISC;
class TESGlobal;

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class TESValueForm
{
public:
    virtual ~TESValueForm();

    int32_t m_value;                                // 08
};

class BGSCraftingUseSound
{
public:
    virtual ~BGSCraftingUseSound();

    BGSSoundDescriptorForm* m_craftingUseSound;     // 08
};

class BGSComponent : public TESBoundObject, public TESFullName, public TESValueForm, public BGSCraftingUseSound
{
public:
    bool Load(TESFile* file);

    TESObjectMISC* m_scrapItem;                     // 98
    TESGlobal* m_modScrapScalar;                    // a0
};

// src: RTTI (BGSComponent vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSComponent::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 8)
        return false;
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
        case CHUNK_DATA:
            TESForm_LoadData(file, 0, 0);
            break;
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->TESFullName_LoadFullNameChunk(file);
            break;
        case CHUNK_CUSD: {
            uint32_t formID = 0;
            if (file->TESFile_GetChunkData(&formID, 4))
                m_craftingUseSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_SNAM: {
            uint32_t formID;
            file->TESFile_GetChunkData(&formID, 4);
            m_craftingUseSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_MNAM: {
            uint32_t formID = 0;
            if (file->TESFile_GetChunkData(&formID, 4))
                m_scrapItem = (TESObjectMISC*)(uintptr_t)formID;
            break;
        }
        case CHUNK_GNAM: {
            uint32_t formID = 0;
            if (file->TESFile_GetChunkData(&formID, 4))
                m_modScrapScalar = (TESGlobal*)(uintptr_t)formID;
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
}   // namespace f4m_1402cd4a0

// @f4 0x1402cd7b0
// BGSComponent::InitItemImpl   bgscomponent.cpp:108
namespace f4m_1402cd7c0 {
class TESFile;
class TESObjectMISC;
class TESGlobal;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
};

class TESObjectMISC : public TESForm
{
};

class TESGlobal : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);

// src: RTTI (class name), virtual function slot 22
class BGSComponent : public TESForm
{
public:
    void BGSComponent_InitItemImpl();

    char pad08[0x98 - 0x08];
    union
    {
        uint32_t scrapItemId;           // 0x98
        TESObjectMISC* scrapItem;
    };
    union
    {
        uint32_t modScrapScalarId;      // 0xa0
        TESGlobal* modScrapScalar;
    };
};

void BGSComponent::BGSComponent_InitItemImpl()
{
    uint32_t id = scrapItemId;
    if (id)
    {
        AddCompileIndex(id, GetFile(-1));
        scrapItem = dynamic_cast<TESObjectMISC*>(TESForm_GetFormByNumericID(id));
    }
    id = modScrapScalarId;
    if (id)
    {
        AddCompileIndex(id, GetFile(-1));
        modScrapScalar = dynamic_cast<TESGlobal*>(TESForm_GetFormByNumericID(id));
    }
}
}   // namespace f4m_1402cd7c0

// @f4 0x1402cd870
// BGSComponent::GetModScrapItemScalar   bgscomponent.cpp:119
namespace f4m_1402cd880 {
struct Settings1402cd880 {
    uint8_t unk00[0x30];
    float value;
};

struct Owner1402cd880 {
    uint8_t unk00[0xa0];
    Settings1402cd880* settings;
};

extern const float DAT_142c48d60;

// The value from the owner's settings, or the default when it has none.
float BGSComponent_GetModScrapItemScalar(Owner1402cd880* owner)
{
    if (owner->settings)
        return owner->settings->value;
    return DAT_142c48d60;
}
}   // namespace f4m_1402cd880

// @f4 0x1402cd8a0
// GetComponentsCMPO   bgscomponent.cpp:31
namespace f4m_1402cd8b0 {
extern "C" void* GetComponentsCMPO_f(void* self, uint32_t type)
{
    if (type == 0x53554343)
    {
        if (self != nullptr)
        {
            return reinterpret_cast<uint8_t*>(self) + 0x88;
        }
    }
    return nullptr;
}
}   // namespace f4m_1402cd8b0

// @f4 0x1402cd8c0
// <lambda_2994c79bc4171d04fefba246632ce871>::<lambda_2994c79bc4171d04fefba246632ce871>   bsqueuedresourcecollection.h:216
namespace f4m_1402cd8d0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_2994c79b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402cd8d0

// @f4 0x1402cd8d0
// <lambda_2994c79bc4171d04fefba246632ce871>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402cd8e0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_2994c79b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402cd8e0

// @f4 0x1402cd950
// <lambda_d0f47a563a207daf40c8e7aa47f3d74f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402cd960 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d0f47a56_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402cd960

// @f4 0x1402cd9e0
// <lambda_4ac3abc624c6b30a7e0e5d3480a1e222>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402cd9f0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_4ac3abc6_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402cd9f0

// @f4 0x1402cda00
// <lambda_4ac3abc624c6b30a7e0e5d3480a1e222>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402cda10 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_4ac3abc6(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1402cda10

// @f4 0x1402cda50
// <lambda_b2d37a970a7d0eed475146b1799d67ca>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402cda60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b2d37a97_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402cda60

// @f4 0x1402cdaa0
// <lambda_b2d37a970a7d0eed475146b1799d67ca>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402cdab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b2d37a97(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402cdab0

// @f4 0x1402cdd20
// BGSComponent::~BGSComponent
namespace f4m_1402cdd30 {
struct Member70
{
	char data[0x8];
};

struct Member78
{
	char data[0x10];
};

struct Member88
{
	char data[0x8];
};

struct Object
{
	char pad00[0x68];
	void** pVtable68;
	Member70 k70;
	Member78 k78;
	Member88 k88;
};
void BGSCraftingUseSound_dtor(void* apThis);
void TESValueForm_dtor(void* apThis);
void BSFixedStringCS_dtor(void* apThis);
extern void* DAT_142c4bf38[];
void TESBoundObject_dtor(Object* apThis);

void BGSComponent_dtor(Object* apThis)
{
	BGSCraftingUseSound_dtor(&apThis->k88);
	TESValueForm_dtor(&apThis->k78);
	BSFixedStringCS_dtor(&apThis->k70);
	apThis->pVtable68 = DAT_142c4bf38;
	TESBoundObject_dtor(apThis);
}
}   // namespace f4m_1402cdd30

// @f4 0x1402cdea0
// BGSComponent::`scalar deleting destructor'
namespace f4m_1402cdeb0 {
extern "C" void BGSCraftingUseSound_dtor(void* p);
extern "C" void TESValueForm_dtor(void* p);
extern "C" void BSFixedStringCS_dtor(void* p);
extern "C" void TESBoundObject_dtor(void* p);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, void* c);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

struct BaseFormComponent {
    BaseFormComponent() {}
    virtual void f();
};

void* BGSComponent_scalar_deleting_destructor(void* p, int flags) {
    BGSCraftingUseSound_dtor((char*)p + 0x88);
    TESValueForm_dtor((char*)p + 0x78);
    BSFixedStringCS_dtor((char*)p + 0x70);
    ((BaseFormComponent*)((char*)p + 0x68))->BaseFormComponent::BaseFormComponent();
    TESBoundObject_dtor(p);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1402cdeb0

// @f4 0x1429c0960
// `anonymous namespace'::`dynamic initializer for 'CMPOregister''   bgscomponent.cpp:42
namespace f4m_1429c0970 {
extern unsigned char DAT_1458e2e00[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsCMPO_f();

void init_CMPOregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e2e00, 8, GetComponentsCMPO_f);
}
}   // namespace f4m_1429c0970

// @f4 0x1429c09c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c09d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c09d0

// @f4 0x1429c09d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c09e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c09e0

// @f4 0x1429c09f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c0a00 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c0a00

// @f4 0x1429c0a10
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c0a20 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c0a20

// @f4 0x1429c0a30
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c0a40 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c0a40

// @f4 0x1429c0a50
// `anonymous namespace'::`dynamic initializer for 'sComponentFactory''   bgscomponent.cpp:41
namespace f4m_1429c0a60 {
extern void* sComponentFactory_f;
extern void* DAT_142c6c938[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sComponentFactory();
int atexit_f(void (*apFunc)());

void init_sComponentFactory()
{
	IFormFactory_RegisterFormFactory(8, &sComponentFactory_f);
	sComponentFactory_f = DAT_142c6c938;
	atexit_f(destroy_sComponentFactory);
}
}   // namespace f4m_1429c0a60

// @f4 0x1429c0a80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c0a90 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e2e24;
extern "C" float DAT_1458e2e28;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e2e24 = v;
    DAT_1458e2e28 = v;
}
}   // namespace f4m_1429c0a90

// @f4 0x1429c0ab0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c0ac0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e2e14;
extern "C" float DAT_1458e2e18;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e2e14 = v;
    DAT_1458e2e18 = v;
}
}   // namespace f4m_1429c0ac0

// @f4 0x142b62440
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b62450 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b62450() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b62450
