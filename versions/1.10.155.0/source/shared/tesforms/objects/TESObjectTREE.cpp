#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140346fa0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140346fb0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140346fb0

// @f4 0x140346fc0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140346fd0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140346fd0

// @f4 0x140347000
// TESObjectTREE::TESObjectTREE   tesobjecttree.cpp:72
namespace f4m_140347010 {
uint64_t TESBoundObject_ctor();
uint64_t BGSModelMaterialSwap_ctor(uint64_t);
uint64_t BGSLocalizedString_ctor(uint64_t);
uint64_t TESProduceForm_ctor(uint64_t);

extern unsigned char DAT_142c4c1b8[];
extern unsigned char DAT_142c7eb58[];
extern unsigned char DAT_142c7ee98[];
extern unsigned char DAT_142c7eef8[];
extern unsigned char DAT_142c7ef48[];

uint64_t TESObjectTREE_ctor(uint64_t arg1)
{
    TESBoundObject_ctor();
    BGSModelMaterialSwap_ctor(arg1 + 0x68);
    *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = reinterpret_cast<uintptr_t>(DAT_142c4c1b8);
    BGSLocalizedString_ctor(arg1 + 0xb0);
    TESProduceForm_ctor(arg1 + 0xb8);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7eb58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x108) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c7ee98);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x28;
    *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = reinterpret_cast<uintptr_t>(DAT_142c7eef8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xd8) = 0x3f800000;
    *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = reinterpret_cast<uintptr_t>(DAT_142c7ef48);
    *reinterpret_cast<uint32_t*>(arg1 + 0xdc) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0xe0) = 0x3cf5c28f;
    *reinterpret_cast<uint32_t*>(arg1 + 0xe4) = 0x3f19999a;
    *reinterpret_cast<uint32_t*>(arg1 + 0xe8) = 0x3e4ccccd;
    *reinterpret_cast<uint32_t*>(arg1 + 0xec) = 0x3ecccccd;
    *reinterpret_cast<uint32_t*>(arg1 + 0xf0) = 0x3d99999a;
    *reinterpret_cast<uint32_t*>(arg1 + 0xf4) = 0x3ccccccd;
    *reinterpret_cast<uint32_t*>(arg1 + 0xf8) = 0x3d0f5c29;
    *reinterpret_cast<uint32_t*>(arg1 + 0xfc) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x100) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x104) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x110) = 2;
    return arg1;
}
}   // namespace f4m_140347010

// @f4 0x140347130
// TESObjectTREE::~TESObjectTREE   tesobjecttree.cpp:80
namespace f4m_140347140 {
extern "C" void TESForm_ClearData(void* self);
extern "C" void BaseTreeData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BGSModelMaterialSwap_dtor(void* self);
extern "C" void TESBoundObject_dtor(void* self);
extern "C" void* DAT_142c7eb58;
extern "C" void* DAT_142c7ee98;
extern "C" void* DAT_142c7eef8;
extern "C" void* DAT_142c7ef48;
extern "C" void* DAT_142c4bf38;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_140347140 {
    uint8_t unk00[0x68];
    uint8_t unk68[0x40];
    uint8_t unk_a8[0x8];
    uint8_t unk_b0[0x8];
    uint8_t unk_b8[0x50];
    void* unk_108;
};

extern "C" void TESObjectTREE_dtor(Cls_140347140* self)
{
    *reinterpret_cast<void**>(self) = &DAT_142c7eb58;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x68) = &DAT_142c7ee98;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xa8) = &DAT_142c7eef8;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xb8) = &DAT_142c7ef48;
    TESForm_ClearData(self);
    void* rdi = self->unk_108;
    if (rdi != nullptr) {
        BaseTreeData_dtor(rdi);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
    }
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xb8) = &DAT_142c4bf38;
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 0xb0);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xa8) = &DAT_142c4bf38;
    BGSModelMaterialSwap_dtor(reinterpret_cast<uint8_t*>(self) + 0x68);
    TESBoundObject_dtor(self);
}
}   // namespace f4m_140347140

// @f4 0x140347210
// TESObjectTREE::Load   tesobjecttree.cpp:110
namespace f4m_140347220 {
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
    CHUNK_MODD = 0x44444F4D,
    CHUNK_MOSD = 0x44534F4D,
    CHUNK_MODS = 0x53444F4D,
    CHUNK_MODC = 0x43444F4D,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_PFIG = 0x47494650,
    CHUNK_PFPC = 0x43504650,
    CHUNK_CNAM = 0x4D414E43,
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

class BGSTextureSet;
class BGSSoundDescriptorForm;

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class TESModelTextureSwap : public TESModel
{
public:
    void* m_alternateTextures;      // 30
    float m_colorRemapIndex;        // 38
};

// Seasonal production of a flora or tree (PFPC).  src: modding community (TESProduceForm::production)
struct ProducePercentages
{
    uint8_t m_seasons[4];
};

class TESProduceForm
{
public:
    virtual ~TESProduceForm();

    BGSSoundDescriptorForm* m_harvestSound;     // 08
    TESForm* m_produceItem;                     // 10
    ProducePercentages m_production;            // 18
};

// CNAM of a tree.  src: modding community (TESObjectTREE::data)
struct TESObjectTREEData
{
    uint8_t pad00[0x30];
};

class TESObjectTREE : public TESBoundObject, public TESModelTextureSwap, public TESFullName, public TESProduceForm
{
public:
    bool Load(TESFile* file);

    TESObjectTREEData m_data;       // d8
};

// src: RTTI (TESObjectTREE vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESObjectTREE::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0x28)
        return false;
    TESForm_LoadForm(file);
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
        case CHUNK_MODL:
        case CHUNK_MODT:
        case CHUNK_MODD:
        case CHUNK_MOSD:
            static_cast<TESModelTextureSwap*>(this)->TESModel_LoadModelChunk(file);
            break;
        case CHUNK_MODS: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            static_cast<TESModelTextureSwap*>(this)->m_alternateTextures = (void*)(uintptr_t)formID;
            break;
        }
        case CHUNK_MODC: {
            float colorRemap = 0.0f;
            file->TESFile_GetChunkData(&colorRemap, 4);
            static_cast<TESModelTextureSwap*>(this)->m_colorRemapIndex = colorRemap;
            break;
        }
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->TESFullName_LoadFullNameChunk(file);
            break;
        case CHUNK_SNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_harvestSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_PFIG: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_produceItem = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_PFPC: {
            ProducePercentages production;
            file->TESFile_GetChunkData(&production, sizeof(production));
            m_production = production;
            break;
        }
        case CHUNK_CNAM:
            if (file->m_chunkSize == sizeof(TESObjectTREEData))
                file->TESFile_GetChunkData(&m_data, sizeof(m_data));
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
}   // namespace f4m_140347220

// @f4 0x1403475c0
// TESObjectTREE::InitializeData   tesobjecttree.cpp:89
namespace f4m_1403475d0 {
struct Object
{
	char pad00[0xd8];
	unsigned int ud8;
	unsigned int udc;
	unsigned int ue0;
	unsigned int ue4;
	unsigned int ue8;
	unsigned int uec;
	unsigned int uf0;
	unsigned int uf4;
	unsigned int uf8;
	unsigned int ufc;
	unsigned int u100;
	unsigned int u104;
	char pad108[0x8];
	unsigned int u110;
};


void TESObjectTREE_InitializeData(Object* apThis)
{
	apThis->ud8 = 0x3f800000;
	apThis->udc = 0x3f800000;
	apThis->ue0 = 0x3cf5c28f;
	apThis->ue4 = 0x3f19999a;
	apThis->ue8 = 0x3e4ccccd;
	apThis->uec = 0x3ecccccd;
	apThis->uf0 = 0x3d99999a;
	apThis->uf4 = 0x3ccccccd;
	apThis->uf8 = 0x3d0f5c29;
	apThis->ufc = 0x3f800000;
	apThis->u100 = 0x3f800000;
	apThis->u104 = 0x3f800000;
	apThis->u110 = 2;
}
}   // namespace f4m_1403475d0

// @f4 0x140347650
// TESObjectTREE::Activate   tesobjecttree.cpp:193
namespace f4m_140347660 {
struct Object;

class Membera8_Object
{
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual unsigned int V7();
	char data[0x8];
};

struct Memberb8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xa8];
	Membera8_Object ka8;
	Memberb8_Object kb8;
};

unsigned char TESProduceForm_HandleActivate(void*, unsigned __int64, unsigned __int64);

unsigned char TESObjectTREE_Activate(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned int r0 = apThis->ka8.V7();
	if ((unsigned int)r0)
	{
	return TESProduceForm_HandleActivate(&apThis->kb8, auiArg1, auiArg2);

	}
	return 0;
}
}   // namespace f4m_140347660

// @f4 0x1403476c0
// TESObjectTREE::GetActivateText   tesobjecttree.cpp:207
namespace f4m_1403476d0 {
class BSString;
struct Ingredient;

int FormatBSString(BSString* text, const char* format, ...);

// Reference to a placed object; only the form flags are read here.
struct ObjectReference
{
    uint8_t headerData[0x10];
    uint32_t formFlags;  // 0x10

    bool IsHarvested() const { return (formFlags >> 13) & 1; }
};

// Harvestable tree or plant.
struct TreeObject
{
    uint8_t headerData[0xc8];
    Ingredient* produce;  // 0xc8

    bool TESObjectTREE_GetActivateText(ObjectReference* reference, BSString& text);
};

extern const char* DAT_14372fb78;
extern const char* DAT_14372f590;
extern const char DAT_142c72c24[];

bool TESObjectREFR_IsCrimeToActivate(ObjectReference* reference);
const char* TESObjectREFR_GetDisplayFullName(ObjectReference* reference);

// Builds the activation prompt for a plant that still has something to harvest.
bool TreeObject::TESObjectTREE_GetActivateText(ObjectReference* reference, BSString& text)
{
    if (produce && !reference->IsHarvested())
    {
        const char* verb = TESObjectREFR_IsCrimeToActivate(reference) ? DAT_14372f590 : DAT_14372fb78;
        FormatBSString(&text, DAT_142c72c24, TESObjectREFR_GetDisplayFullName(reference), verb);
        return true;
    }
    return false;
}
}   // namespace f4m_1403476d0

// @f4 0x140347750
// TESObjectTREE::ReplaceModel   tesobjecttree.cpp:159
namespace f4m_140347760 {
struct Object;

struct Object
{
	char pad00[0xd8];
	float fd8;
	float fdc;
};

extern unsigned __int64 DAT_1458d0890;
void BSTreeManager_SetTreeFlexibility(unsigned __int64, Object*, float, unsigned int);
void TESObject_ReplaceModel(Object*);

void TESObjectTREE_ReplaceModel(Object* apThis)
{
	BSTreeManager_SetTreeFlexibility(DAT_1458d0890, apThis, apThis->fd8, 0);
	BSTreeManager_SetTreeFlexibility(DAT_1458d0890, apThis, apThis->fdc, 1);
	TESObject_ReplaceModel(apThis);
}
}   // namespace f4m_140347760

// @f4 0x1403477b0
// TESObjectTREE::OnRemove3D   tesobjecttree.cpp:167
namespace f4m_1403477c0 {
extern void* DAT_1458d0890;
void BSTreeManager_RemoveTree(void*);

void TESObjectTREE_OnRemove3D()
{
    BSTreeManager_RemoveTree(DAT_1458d0890);
}
}   // namespace f4m_1403477c0

// @f4 0x1403477d0
// TESObjectTREE::OnCheckModels   tesobjecttree.cpp:174
namespace f4m_1403477e0 {
// Does nothing (an empty override or callback).
void TESObjectTREE_OnCheckModels()
{
}
}   // namespace f4m_1403477e0

// @f4 0x1403477e0
// TESObjectTREE::OnCopyReference   tesobjecttree.cpp:179
namespace f4m_1403477f0 {
// Does nothing (an empty override or callback).
void TESObjectTREE_OnCopyReference()
{
}
}   // namespace f4m_1403477f0

// @f4 0x1403477f0
// TESObjectTREE::OnFinishScale   tesobjecttree.cpp:184
namespace f4m_140347800 {
class TESObjectTREE;

// src: RTTI and CommonLibF4, TESObjectTREE::OnFinishScale, slot 0x66.
extern "C" void TESObjectTREE_OnFinishScale(TESObjectTREE*)
{
}
}   // namespace f4m_140347800

// @f4 0x140347800
// `anonymous namespace'::GetComponentsTREE   tesobjecttree.cpp:35
namespace f4m_140347810 {
struct Object_140347810
{
    uint8_t unk00[0x68];
    uint8_t field68[0x40];   
    uint8_t fieldA8[0x10];   
    uint8_t fieldB8[0x08];   
};

void* GetComponentsTREE_f(Object_140347810* object, uint32_t type)
{
    if (type == 0x44525043)
        return object != 0 ? &object->fieldB8 : 0;
    if (type == 0x534d4d43)
        return object != 0 ? &object->field68 : 0;
    if (type == 0x4e4c4643)
        return object != 0 ? &object->fieldA8 : 0;
    return 0;
}
}   // namespace f4m_140347810

// @f4 0x140347850
// <lambda_38d5482e3fc5b5f89250f443079e25ed>::<lambda_38d5482e3fc5b5f89250f443079e25ed>   bsqueuedresourcecollection.h:216
namespace f4m_140347860 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_38d5482e_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140347860

// @f4 0x140347860
// <lambda_38d5482e3fc5b5f89250f443079e25ed>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140347870 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_38d5482e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140347870

// @f4 0x1403478e0
// <lambda_a2d2579761797f13f6beb1cb8a4fdac6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403478f0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a2d25797_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403478f0

// @f4 0x140347970
// <lambda_c47cfe9021fdfd1fbc36844d19ea3f77>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140347980 {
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

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_c47cfe90_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140347980

// @f4 0x1403479c0
// <lambda_c47cfe9021fdfd1fbc36844d19ea3f77>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403479d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c47cfe90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403479d0

// @f4 0x140347a40
// <lambda_be13b403702fcc38ea52f0b1f631511e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140347a50 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_be13b403_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140347a50

// @f4 0x140347a60
// <lambda_be13b403702fcc38ea52f0b1f631511e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140347a70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_be13b403(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140347a70

// @f4 0x140347a90
// ConcreteFormFactory<TESObjectTREE,40>::ConcreteFormFactory<TESObjectTREE,40>   tesform.h:206
namespace f4m_140347aa0 {
class TESForm;
class TESObjectTREE;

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
ConcreteFormFactory<TESObjectTREE, 40>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(40, this);
}
}   // namespace f4m_140347aa0

// @f4 0x140347b00
// BSTArray<BoneData,BSTArrayHeapAllocator>::~BSTArray<BoneData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140347b10 {
struct BoneData;  // BoneData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BoneData, BSTArrayHeapAllocator>
struct BoneDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BoneDataArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140347b10

// @f4 0x140347b40
// BSTArray<NiMatrix3,BSTArrayHeapAllocator>::~BSTArray<NiMatrix3,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140347b50 {
struct NiMatrix3;  // NiMatrix3
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiMatrix3, BSTArrayHeapAllocator>
struct NiMatrix3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiMatrix3Array::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140347b50

// @f4 0x140347b80
// ConcreteFormFactory<TESObjectTREE,40>::~ConcreteFormFactory<TESObjectTREE,40>   tesform.h:207
namespace f4m_140347b90 {
class TESForm;
class TESObjectTREE;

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
ConcreteFormFactory<TESObjectTREE, 40>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(40);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140347b90

// @f4 0x140347be0
// BaseTreeData::~BaseTreeData
namespace f4m_140347bf0 {
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray of plain elements.
struct PlainArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ArrayPair
{
    void* unk00;
    PlainArray first;
    PlainArray second;

    void BaseTreeData_dtor();
};

// Frees both arrays, the second one first.
void ArrayPair::BaseTreeData_dtor()
{
    second.Destroy();
    first.Destroy();
}
}   // namespace f4m_140347bf0

// @f4 0x140347c70
// ConcreteFormFactory<TESObjectTREE,40>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140347c80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectTREE;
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

ConcreteFormFactory<TESObjectTREE, 40>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectTREE, 40>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectTREE, 40>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140347c80
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140347ce0
// ConcreteObjectFormFactory<TESObjectTREE,40,10,3>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140347cf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectTREE;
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

ConcreteFormFactory<TESObjectTREE, 40>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectTREE, 40>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectTREE, 40>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140347cf0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140347d50
// BaseTreeData::`scalar deleting destructor'
namespace f4m_140347d60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BaseTreeData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BaseTreeData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BaseTreeData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140347d60

// @f4 0x140347db0
// TESObjectTREE::`scalar deleting destructor'
namespace f4m_140347dc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESObjectTREE_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectTREE_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESObjectTREE_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140347dc0

// @f4 0x140347e10
// BSTArray<BoneData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140347e20 {
struct BoneData;  // BoneData

// BSTArray<BoneData, BSTArrayHeapAllocator>
struct BoneDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BoneDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140347e20

// @f4 0x140347e40
// BSTArray<NiMatrix3,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140347e50 {
struct NiMatrix3;  // NiMatrix3

// BSTArray<NiMatrix3, BSTArrayHeapAllocator>
struct NiMatrix3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiMatrix3Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140347e50

// @f4 0x140347e70
// ConcreteFormFactory<TESObjectTREE,40>::Create   tesform.h:210
namespace f4m_140347e80 {
class MemoryManager;
class TESObjectTREE;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectTREE* TESObjectTREE_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectTREE, static_cast<ENUM_FORM_ID>(40)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectTREE* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectTREE* ConcreteFormFactory<TESObjectTREE, static_cast<ENUM_FORM_ID>(40)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x118;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESObjectTREE_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140347e80

// @f4 0x140347ee0
// ConcreteFormFactory<TESObjectTREE,40>::GetFormID   tesform.h:219
namespace f4m_140347ef0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectTREE factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectTREEFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x28);
}
}   // namespace f4m_140347ef0

// @f4 0x140347ef0
// ConcreteFormFactory<TESObjectTREE,40>::GetFormName   tesform.h:215
namespace f4m_140347f00 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140347f00

// @f4 0x140347f00
// ConcreteObjectFormFactory<TESObjectTREE,40,10,3>::GetObjectCategory   tesform.h:235
namespace f4m_140347f10 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectTREE factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectTREEFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_140347f10

// @f4 0x140347f10
// ConcreteObjectFormFactory<TESObjectTREE,40,10,3>::GetObjectName   tesform.h:233
namespace f4m_140347f20 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140347f20

// @f4 0x140347f20
// ConcreteObjectFormFactory<TESObjectTREE,40,10,3>::GetObjectType   tesform.h:234
namespace f4m_140347f30 {
class TreeFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_GetObjectType() const;
};

// The factory's registered object type for TESObjectTREE.
unsigned int TreeFormFactory::ConcreteObjectFormFactory_GetObjectType() const
{
    return 10;
}
}   // namespace f4m_140347f30

// @f4 0x140347f30
// TESObjectTREE::QBranchFlexibility   tesobjecttree.h:49
namespace f4m_140347f40 {
float TESObjectTREE_QBranchFlexibility(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0xdc);
}
}   // namespace f4m_140347f40

// @f4 0x140347f40
// TESObjectTREE::QTrunkFlexibility   tesobjecttree.h:47
namespace f4m_140347f50 {
struct Obj {
    char m_pad_0x0[0xd8];
    float m_value;
};

float TESObjectTREE_QTrunkFlexibility(Obj* self) { return self->m_value; }
}   // namespace f4m_140347f50

// @f4 0x1429c6510
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c6520 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c6520

// @f4 0x1429c6520
// `anonymous namespace'::`dynamic initializer for 'TREEregister''   tesobjecttree.cpp:49
namespace f4m_1429c6530 {
extern unsigned char DAT_1458e3d60[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsTREE_f();

void init_TREEregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3d60, 0x28, GetComponentsTREE_f);
}
}   // namespace f4m_1429c6530

// @f4 0x1429c6540
// `anonymous namespace'::`dynamic initializer for 'sTreeFactory''   tesobjecttree.cpp:28
namespace f4m_1429c6550 {
extern void* sTreeFactory_f;
extern void* DAT_142c7efd8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sTreeFactory();
int atexit_f(void (*apFunc)());

void init_sTreeFactory()
{
	IFormFactory_RegisterFormFactory(0x28, &sTreeFactory_f);
	sTreeFactory_f = DAT_142c7efd8;
	atexit_f(destroy_sTreeFactory);
}
}   // namespace f4m_1429c6550
