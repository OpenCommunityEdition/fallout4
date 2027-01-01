#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"

// @f4 0x14049e960
// BGSAcousticSpace::BGSAcousticSpace   bgsacousticspace.cpp:35
namespace f4m_14049e970 {
struct TESFileArray;
struct TemplateItem;
struct BGSTransform;
struct BGSSoundDescriptorForm;
struct TESRegion;
struct BGSReverbParameters;

struct FormHeader {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

struct TemplateItemAllocation {
    TemplateItem** data;
    uint32_t capacity;
};

struct TemplateItems {
    const void* dispatch;
    TemplateItemAllocation storage;
    uint32_t size;
};

struct PreviewTransform {
    const void* dispatch;
    BGSTransform* transform;
};

struct TESBoundObject : FormHeader {
    int16_t boundMin[3];
    int16_t boundMax[3];
    TemplateItems objectTemplate;
    PreviewTransform previewTransform;
    const void* soundTagDispatch;
};

struct BGSAcousticSpace : TESBoundObject {
    BGSSoundDescriptorForm* loopingSound;
    TESRegion* soundRegion;
    BGSReverbParameters* reverbType;
    uint16_t weatherAttenMillibels;
    bool isInterior;
};

extern const void* const DAT_142c8af98[];
TESBoundObject* TESBoundObject_ctor(TESBoundObject* object);

// RTTI: BGSAcousticSpace.
extern "C" BGSAcousticSpace* BGSAcousticSpace_ctor(BGSAcousticSpace* space)
{
    const uint8_t acousticSpaceFormType = 0x13;
    TESBoundObject_ctor(space);
    space->dispatch = DAT_142c8af98;
    space->formType = acousticSpaceFormType;
    space->loopingSound = nullptr;
    space->soundRegion = nullptr;
    space->reverbType = nullptr;
    space->weatherAttenMillibels = 0;
    space->isInterior = false;
    return space;
}
}   // namespace f4m_14049e970

// @f4 0x14049e9d0
// BGSAcousticSpace::InitializeData   bgsacousticspace.cpp:47
namespace f4m_14049e9e0 {
// Sets an acoustic space form's data to its defaults: no sounds, region or reverb, no weather attenuation, not
// interior.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;
class TESRegion;
class BGSReverbParameters;

// src: RTTI (BGSAcousticSpace)
class BGSAcousticSpace
{
public:
    void BGSAcousticSpace_InitializeData();

    unsigned char unknown000[0x68];
    BGSSoundDescriptorForm* loopingSound;
    TESRegion* soundRegion;
    BGSReverbParameters* reverbType;
    uint16_t weatherAttenMillibels;
    bool isInterior;
};

void BGSAcousticSpace::BGSAcousticSpace_InitializeData()
{
    loopingSound = 0;
    soundRegion = 0;
    reverbType = 0;
    weatherAttenMillibels = 0;
    isInterior = false;
}
}   // namespace f4m_14049e9e0

// @f4 0x14049ea00
// BGSAcousticSpace::Load   bgsacousticspace.cpp:80
namespace f4m_14049ea10 {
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
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_RDAT = 0x54414452,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_WNAM = 0x4D414E57,
    CHUNK_XTRI = 0x49525458,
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

class BGSSoundDescriptorForm;
class TESRegion;
class BGSReverbParameters;

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class BGSAcousticSpace : public TESBoundObject
{
public:
    bool Load(TESFile* file);

    BGSSoundDescriptorForm* m_loopingSound;     // 68
    TESRegion* m_soundRegion;                   // 70
    BGSReverbParameters* m_reverbParameters;    // 78
    uint16_t m_weatherAttenuation;              // 80
    bool m_isInterior;                          // 82
};

// src: RTTI (BGSAcousticSpace vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSAcousticSpace::Load(TESFile* file)
{
    uint32_t formID = 0;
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
        case CHUNK_SNAM:
            formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_loopingSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        case CHUNK_RDAT:
            formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_soundRegion = (TESRegion*)(uintptr_t)formID;
            break;
        case CHUNK_BNAM:
            formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_reverbParameters = (BGSReverbParameters*)(uintptr_t)formID;
            break;
        case CHUNK_WNAM:
            file->TESFile_GetChunkData(&m_weatherAttenuation, 2);
            break;
        case CHUNK_XTRI: {
            uint8_t isInterior = 0;
            file->TESFile_GetChunkData(&isInterior, 1);
            m_isInterior = isInterior != 0;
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
}   // namespace f4m_14049ea10

// @f4 0x14049ece0
// BGSAcousticSpace::InitItemImpl   bgsacousticspace.cpp:57
namespace f4m_14049ecf0 {
// src: RTTI
class TESFile;

// src: RTTI - the engine's form base.
class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& index, TESFile* file);
};

// src: RTTI
class TESRegion : public TESForm
{
public:
    virtual ~TESRegion();
};

// src: RTTI
class BGSReverbParameters : public TESForm
{
public:
    virtual ~BGSReverbParameters();
};

union FormSlot_14049ecf0
{
    uint32_t formID;
    TESForm* form;
};

void* BGSAudio_GetSoundDescriptor(uint32_t formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInitialized(TESForm* form, bool value);

// src: RTTI
class BGSAcousticSpace : public TESForm
{
public:
    void BGSAcousticSpace_InitItemImpl();

    uint64_t unk08;
    uint32_t flags10;
    uint32_t unk14;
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
    FormSlot_14049ecf0 unk68;
    FormSlot_14049ecf0 region;
    FormSlot_14049ecf0 reverb;
};

void BGSAcousticSpace::BGSAcousticSpace_InitItemImpl()
{
    if ((uint8_t)(flags10 >> 3) & 1)
        return;

    uint32_t formID = unk68.formID;
    if (formID)
    {
        TESForm::AddCompileIndex(formID, GetFile(-1));
        unk68.form = (TESForm*)BGSAudio_GetSoundDescriptor(formID);
    }

    formID = region.formID;
    if (formID)
    {
        TESForm::AddCompileIndex(formID, GetFile(-1));
        region.form = dynamic_cast<TESRegion*>(TESForm_GetFormByNumericID(formID));
    }

    formID = reverb.formID;
    if (formID)
    {
        TESForm::AddCompileIndex(formID, GetFile(-1));
        reverb.form = dynamic_cast<BGSReverbParameters*>(TESForm_GetFormByNumericID(formID));
    }

    TESForm_SetInitialized(this, true);
}
}   // namespace f4m_14049ecf0

// @f4 0x14049ede0
// BGSAcousticSpace::Clone3D   bgsacousticspace.cpp:144
namespace f4m_14049edf0 {
class FUN_14049edf0_Object
{
public:
    virtual void Unk000();
    virtual void DeleteThis(); // 0x08
    volatile long refCount;    // 0x08
};

// Reasoned: clears the held pointer and drops its reference.
void BGSAcousticSpace_Clone3D(void* unused1, void* unused2, FUN_14049edf0_Object** held)
{
    FUN_14049edf0_Object* object = *held;
    if (object)
    {
        *held = NULL;
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_14049edf0

// @f4 0x14049ee10
// BGSAcousticSpace::UnClone3D   bgsacousticspace.cpp:157
namespace f4m_14049ee20 {
class BGSAcousticSpace;
void TESObject_ClearRequesterHandle(BGSAcousticSpace* space);

class BGSAcousticSpace {
public:
    virtual void BGSAcousticSpace_UnClone3D();
};

void BGSAcousticSpace::BGSAcousticSpace_UnClone3D()
{
    TESObject_ClearRequesterHandle(this);
}
}   // namespace f4m_14049ee20

// @f4 0x14049f190
// BGSAcousticSpace::`scalar deleting destructor'
namespace f4m_14049f1a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESBoundObject_dtor(void* object);

// src: RTTI (BGSAcousticSpace, vtable slot 0 is its scalar deleting destructor)
class BGSAcousticSpace
{
public:
	virtual ~BGSAcousticSpace() { TESBoundObject_dtor(this); }

	void* BGSAcousticSpace_scalar_deleting_destructor(unsigned int flags);
};

void* BGSAcousticSpace::BGSAcousticSpace_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSAcousticSpace::~BGSAcousticSpace();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14049f1a0

// @f4 0x14049f1f0
// ConcreteFormFactory<BGSAcousticSpace,19>::Create   tesform.h:210
namespace f4m_14049f200 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const void* DAT_142c8af98[];

class BGSAcousticSpace
{
public:
    const void* const* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    const void* const* templateItemsVtable;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* loopingSound;
    void* soundRegion;
    void* reverbType;
    uint16_t unk80;
    uint8_t unk82;

    BGSAcousticSpace* TESBoundObject_ctor();
};

template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual T* DoCreate();
};

// src: RTTI
template <>
BGSAcousticSpace* ConcreteFormFactory<BGSAcousticSpace, 0x13>::DoCreate()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    BGSAcousticSpace* form = static_cast<BGSAcousticSpace*>(DAT_1438cc980.Allocate(0x88, 0, false));
    if (form)
    {
        form->TESBoundObject_ctor();
        form->formType = 0x13;
        form->vtable = DAT_142c8af98;
        form->loopingSound = 0;
        form->soundRegion = 0;
        form->reverbType = 0;
        form->unk80 = 0;
        form->unk82 = 0;
        return form;
    }
    return 0;
}
}   // namespace f4m_14049f200

// @f4 0x1429cf590
// `anonymous namespace'::`dynamic initializer for 'sAcousticSpaceFactory''   bgsacousticspace.cpp:30
namespace f4m_1429cf5a0 {
extern void* sAcousticSpaceFactory_f;
extern void* DAT_142c8b328[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sAcousticSpaceFactory();
int atexit_f(void (*apFunc)());

void init_sAcousticSpaceFactory()
{
	IFormFactory_RegisterFormFactory(0x13, &sAcousticSpaceFactory_f);
	sAcousticSpaceFactory_f = DAT_142c8b328;
	atexit_f(destroy_sAcousticSpaceFactory);
}
}   // namespace f4m_1429cf5a0
