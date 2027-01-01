#include "f4_common.h"
#include <stdint.h>

// @f4 0x14055b000
// BGSAssociationType::BGSAssociationType   bgsassociationtype.cpp:25
namespace f4m_14055b010 {
// The BGSAssociationType vtable.  src: RTTI (??_7BGSAssociationType@@6B@)
extern "C" char DAT_142cb20b8[];

// Constructs the base form object.  src: reasoned name
extern "C" void TESForm_ctor(void* self);

// Constructs one inline string element.  src: reasoned name
extern "C" void BSFixedStringCS_ctor(void* element);

// Finishes initialisation of the association type.  src: reasoned name
extern "C" void BGSAssociationType_InitializeData(void* self);

// An association type with four inline strings.  src: reasoned name
struct BGSAssociationType {
    void* vtable;       // +0x00
    char pad08[0x12];   // +0x08
    uint8_t field1a;    // +0x1a
    char pad1b[5];      // +0x1b
    void* strings[4];   // +0x20
};

// Builds an association type: base object, vtable, four strings and the
// default type byte.  src: reasoned name
BGSAssociationType* BuildAssociationType(BGSAssociationType* self)
{
    TESForm_ctor(self);
    self->vtable = DAT_142cb20b8;

    void** element = &self->strings[0];
    int remaining = 3;
    do {
        BSFixedStringCS_ctor(element);
        ++element;
    } while (--remaining >= 0);

    self->field1a = 0x7F;
    BGSAssociationType_InitializeData(self);
    return self;
}
}   // namespace f4m_14055b010

// @f4 0x14055b070
// BGSAssociationType::~BGSAssociationType   bgsassociationtype.cpp:33
namespace f4m_14055b080 {
extern void* DAT_142cb20b8[]; // ??_7BGSAssociationType@@6B@

// src: Bethesda's BSFixedString
struct BSFixedString_14055b080
{
    void BSFixedStringCS_dtor(); // destructor
    void* data;
};

// src: RTTI
class BGSAssociationType
{
public:
    void BGSAssociationType_dtor();
    void TESForm_ClearData(); // releases the form's data
    void TESForm_dtor(); // TESForm destructor

    void**                  vtable;   // 0x00
    uint8_t                 unk08[0x18];
    BSFixedString_14055b080 names[4]; // 0x20: parent/child titles, male and female
};

// Destructor.
void BGSAssociationType::BGSAssociationType_dtor()
{
    vtable = DAT_142cb20b8;
    TESForm_ClearData();
    BSFixedString_14055b080* name = names + 4;
    for (int32_t i = 3; i >= 0; --i)
        (--name)->BSFixedStringCS_dtor();
    TESForm_dtor();
}
}   // namespace f4m_14055b080

// @f4 0x14055b0d0
// BGSAssociationType::InitializeData   bgsassociationtype.cpp:40
namespace f4m_14055b0e0 {
// src: RTTI (BGSAssociationType vtable, slot 7 = TESForm::InitializeData, as bound for TESWeather). Clears the flags
// and resets the four association titles (parent/child x male/female) to empty case-sensitive strings.

class BSFixedStringCS;
BSFixedStringCS* BSFixedStringCS_ctor_2(BSFixedStringCS* string, const char* text) throw();          // BSFixedStringCS(const char*) constructor, returns the string
void BSFixedStringCS_dtor(BSFixedStringCS* string) throw();                                 // ~BSFixedStringCS
BSFixedStringCS* BSFixedStringCS_op_assign(BSFixedStringCS* string, const BSFixedStringCS& rhs) throw(); // operator=

class BSFixedStringCS
{
public:
    BSFixedStringCS() {}
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
    BSFixedStringCS& operator=(const BSFixedStringCS& rhs) { BSFixedStringCS_op_assign(this, rhs); return *this; }

    void* data;
};

class BGSAssociationType
{
public:
    virtual ~BGSAssociationType();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();

    char unk08[0x20 - 0x08];
    BSFixedStringCS associationTitles[2][2];   // 20
    uint32_t flags;                            // 40
};

void BGSAssociationType::InitializeData()
{
    flags = 0;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
        {
            BSFixedStringCS empty;
            associationTitles[i][j] = *BSFixedStringCS_ctor_2(&empty, 0);
        }
}
}   // namespace f4m_14055b0e0

// @f4 0x14055b150
// BGSAssociationType::Load   bgsassociationtype.cpp:55
namespace f4m_14055b160 {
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
    CHUNK_MPRT = 0x5452504D,
    CHUNK_FPRT = 0x54525046,
    CHUNK_MCHT = 0x5448434D,
    CHUNK_FCHT = 0x54484346,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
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

// stand-in: BSFixedString (constructor, assignment and destructor not bound yet; called by placeholder)
struct BSFixedString
{
    BSFixedString* BSFixedStringCS_ctor_2(const char* string);           // constructor, returns this
    void BSFixedStringCS_op_assign(const BSFixedString& other);             // operator=
    void BSFixedStringCS_dtor();                                       // destructor

    const char* m_data;
};

class BGSAssociationType : public TESForm
{
public:
    bool Load(TESFile* file);

    BSFixedString m_maleParentTitle;    // 20
    BSFixedString m_femaleParentTitle;  // 28
    BSFixedString m_maleChildTitle;     // 30
    BSFixedString m_femaleChildTitle;   // 38
    uint32_t m_flags;                   // 40
};

// src: RTTI (BGSAssociationType vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSAssociationType::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    if (file->TESFile_GetTESForm() != 0x7f) {
        outer.Restore();
        return false;
    }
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
        case CHUNK_MPRT: {
            char title[0x104];
            file->TESFile_GetChunkData(title, sizeof(title));
            BSFixedString string;
            m_maleParentTitle.BSFixedStringCS_op_assign(*string.BSFixedStringCS_ctor_2(title));
            string.BSFixedStringCS_dtor();
            break;
        }
        case CHUNK_FPRT: {
            char title[0x104];
            file->TESFile_GetChunkData(title, sizeof(title));
            BSFixedString string;
            m_femaleParentTitle.BSFixedStringCS_op_assign(*string.BSFixedStringCS_ctor_2(title));
            string.BSFixedStringCS_dtor();
            break;
        }
        case CHUNK_MCHT: {
            char title[0x104];
            file->TESFile_GetChunkData(title, sizeof(title));
            BSFixedString string;
            m_maleChildTitle.BSFixedStringCS_op_assign(*string.BSFixedStringCS_ctor_2(title));
            string.BSFixedStringCS_dtor();
            break;
        }
        case CHUNK_FCHT: {
            char title[0x104];
            file->TESFile_GetChunkData(title, sizeof(title));
            BSFixedString string;
            m_femaleChildTitle.BSFixedStringCS_op_assign(*string.BSFixedStringCS_ctor_2(title));
            string.BSFixedStringCS_dtor();
            break;
        }
        case CHUNK_DATA:
            file->TESFile_GetChunkData(&m_flags, 4);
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
    TESForm_SetInitialized(true);
    outer.Restore();
    return true;
}
}   // namespace f4m_14055b160

// @f4 0x14055b470
// BGSAssociationType::GetAssociationLabel   bgsassociationtype.cpp:122
namespace f4m_14055b480 {
uint64_t BSFixedStringCS_QString(uint64_t);

void BGSAssociationType_GetAssociationLabel(int64_t argument1,int argument2,int argument3)

{
  char *destination1;
  
  destination1 = (char *)BSFixedStringCS_QString((uint64_t)(argument1 + ((int64_t)argument3 + ((int64_t)argument2 + 2) * 2) *
                                                 8));
  if (((destination1 == (char *)0x0) || (*destination1 == '\0')) && (argument3 == 1)) {
    BSFixedStringCS_QString((uint64_t)(argument1 + ((int64_t)argument2 + 2) * 0x10));
  }
  return;
}
}   // namespace f4m_14055b480

// @f4 0x14055b680
// BGSAssociationType::`scalar deleting destructor'
namespace f4m_14055b690 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142cb20b8[];

struct SubObj_14055b690
{
    uint64_t unk00;                   
};

struct AssocObj_14055b690
{
    void* vftable;                    
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    SubObj_14055b690 subs[4];         
};

void TESForm_ClearData(AssocObj_14055b690* object);
void BSFixedStringCS_dtor(SubObj_14055b690* sub);
void TESForm_dtor(AssocObj_14055b690* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

AssocObj_14055b690* BGSAssociationType_scalar_deleting_destructor(AssocObj_14055b690* object, int flags)
{
    object->vftable = DAT_142cb20b8;
    TESForm_ClearData(object);

    SubObj_14055b690* current = &object->subs[4];
    int count = 3;
    do {
        --current;
        BSFixedStringCS_dtor(current);
    } while (--count >= 0);

    TESForm_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_14055b690

// @f4 0x1429d2a90
// `anonymous namespace'::`dynamic initializer for 'sFactory''   bgsassociationtype.cpp:19
namespace f4m_1429d2aa0 {
extern void* sFactory_f;
extern void* DAT_142cb2368[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sFactory();
int atexit_f(void (*apFunc)());

void init_sFactory()
{
	IFormFactory_RegisterFormFactory(0x7f, &sFactory_f);
	sFactory_f = DAT_142cb2368;
	atexit_f(destroy_sFactory);
}
}   // namespace f4m_1429d2aa0
