#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1404b4770
// BGSMenuIcon::BGSMenuIcon   bgsmenuicon.cpp:30
namespace f4m_1404b4780 {
extern "C" void TESForm_ctor(void* self);
extern "C" void TESIcon_ctor(void* self);
extern "C" void TESForm_InitializeData(void* self);
extern "C" void* DAT_142c90528;
extern "C" void* DAT_142c90788;

struct BGSMenuIcon_1404b4780 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    void* vtable20;
};

extern "C" BGSMenuIcon_1404b4780* BGSMenuIcon_ctor(BGSMenuIcon_1404b4780* self)
{
    TESForm_ctor(self);
    TESIcon_ctor(&self->vtable20);
    self->vtable = &DAT_142c90528;
    self->vtable20 = &DAT_142c90788;
    TESForm_InitializeData(self);
    self->unk1a = 0x0A;
    return self;
}
}   // namespace f4m_1404b4780

// @f4 0x1404b47c0
// BGSMenuIcon::~BGSMenuIcon   bgsmenuicon.cpp:39
namespace f4m_1404b47d0 {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
};
extern void* DAT_142c90528[];
extern void* DAT_142c90788[];
void TESForm_ClearData(Object* apThis);
void TESTexture_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

void BGSMenuIcon_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c90528;
	apThis->pVtable20 = DAT_142c90788;
	TESForm_ClearData(apThis);
	TESTexture_dtor(&apThis->pVtable20);
	TESForm_dtor(apThis);
}
}   // namespace f4m_1404b47d0

// @f4 0x1404b4810
// BGSMenuIcon::Load   bgsmenuicon.cpp:47
namespace f4m_1404b4820 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_ICON = 0x4E4F4349,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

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
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, size_t alignment);       // constructor: allocates the buffer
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
    virtual bool Load(TESFile* file);                             // slot 9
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

// src: PC_PDB_2019
class TESTexture
{
public:
    virtual ~TESTexture();
    static void LoadTextureChunk(TESTexture* texture, TESFile* file);

    const char* textureName;        // 08 (a BSFixedString)
};

// src: PC_PDB_2019
class TESIcon : public TESTexture
{
};

// src: PC_PDB_2019
class BGSMenuIcon : public TESForm, public TESIcon
{
public:
    virtual bool Load(TESFile* file);
};

// src: PC_PDB_2019 (BGSMenuIcon::Load)
bool BGSMenuIcon::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    if (file->TESFile_GetTESForm() != 0xa) {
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
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_ICON:
            TESTexture::LoadTextureChunk(static_cast<TESIcon*>(this), file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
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
    outer.Restore();
    return true;
}
}   // namespace f4m_1404b4820

// @f4 0x1404b49f0
// ConcreteFormFactory<BGSMenuIcon,10>::ConcreteFormFactory<BGSMenuIcon,10>   tesform.h:206
namespace f4m_1404b4a00 {
class TESForm;
class BGSMenuIcon;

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
ConcreteFormFactory<BGSMenuIcon, 10>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(10, this);
}
}   // namespace f4m_1404b4a00

// @f4 0x1404b4a60
// ConcreteFormFactory<BGSMenuIcon,10>::~ConcreteFormFactory<BGSMenuIcon,10>   tesform.h:207
namespace f4m_1404b4a70 {
class TESForm;
class BGSMenuIcon;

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
ConcreteFormFactory<BGSMenuIcon, 10>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(10);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404b4a70

// @f4 0x1404b4ad0
// ConcreteFormFactory<BGSMenuIcon,10>::`scalar deleting destructor'
namespace f4m_1404b4ae0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(void* factory);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* initFlag);
void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

class BGSMenuIcon {  // src: RTTI
};

template <typename FormT, int FormType>
class ConcreteFormFactory {  // src: RTTI
public:
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(FormType));
        IFormFactory_dtor(this);
    }

    static void FreeMemory(void* ptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    }
};

ConcreteFormFactory<BGSMenuIcon, 10>* ConcreteFormFactory_scalar_deleting_destructor(
    ConcreteFormFactory<BGSMenuIcon, 10>* self,
    uint32_t flags) {  // src: RTTI
    self->ConcreteFormFactory<BGSMenuIcon, 10>::~ConcreteFormFactory();
    if (flags & 1) {
        ConcreteFormFactory<BGSMenuIcon, 10>::FreeMemory(self);
    }
    return self;
}
}   // namespace f4m_1404b4ae0

// @f4 0x1404b4b40
// ConcreteObjectFormFactory<BGSMenuIcon,10,37,9>::`scalar deleting destructor'
namespace f4m_1404b4b50 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c907e8[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMenuIcon; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMenuIcon(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c907e8;
    IFormFactory_UnregisterFormFactory(10);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404b4b50

// @f4 0x1404b4bb0
// BGSMenuIcon::`scalar deleting destructor'
namespace f4m_1404b4bc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c90528[];
extern unsigned char DAT_142c90788[];
extern unsigned char DAT_1438cc980[];
void* TESForm_dtor(void*);
void* TESForm_ClearData(Object*, int);
void* TESTexture_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSMenuIcon_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c90528;
    apArg1->m20 = DAT_142c90788;
    TESForm_ClearData(apArg1, apArg2);
    TESTexture_dtor(&apArg1->m20);
    TESForm_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1404b4bc0

// @f4 0x1404b4c40
// ConcreteFormFactory<BGSMenuIcon,10>::Create   tesform.h:210
namespace f4m_1404b4c50 {
extern "C" void MemoryManager_UpdateInitState(void* self, void* src);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool a4);
extern "C" void TESForm_ctor(void* self);
extern "C" void TESIcon_ctor(void* self);
extern "C" void TESForm_InitializeData(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint8_t DAT_142c90528;
extern "C" uint8_t DAT_142c90788;

struct Cls_1404b4c50 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" Cls_1404b4c50* ConcreteFormFactory_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Cls_1404b4c50* obj = static_cast<Cls_1404b4c50*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (obj != nullptr) {
        TESForm_ctor(obj);
        TESIcon_ctor(reinterpret_cast<uint8_t*>(obj) + 0x20);
        *reinterpret_cast<void**>(obj) = &DAT_142c90528;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x20) = &DAT_142c90788;
        TESForm_InitializeData(obj);
        obj->unk1a = 0xa;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_1404b4c50

// @f4 0x1404b4cd0
// ConcreteFormFactory<BGSMenuIcon,10>::GetFormID   tesform.h:219
namespace f4m_1404b4ce0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMenuIcon factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMenuIconFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0xa);
}
}   // namespace f4m_1404b4ce0

// @f4 0x1404b4ce0
// ConcreteFormFactory<BGSMenuIcon,10>::GetFormName   tesform.h:215
namespace f4m_1404b4cf0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b4cf0

// @f4 0x1404b4cf0
// ConcreteObjectFormFactory<BGSMenuIcon,10,37,9>::GetObjectCategory   tesform.h:235
namespace f4m_1404b4d00 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMenuIcon factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMenuIconFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace f4m_1404b4d00

// @f4 0x1404b4d00
// ConcreteObjectFormFactory<BGSMenuIcon,10,37,9>::GetObjectName   tesform.h:233
namespace f4m_1404b4d10 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b4d10

// @f4 0x1404b4d10
// ConcreteObjectFormFactory<BGSMenuIcon,10,37,9>::GetObjectType   tesform.h:234
namespace f4m_1404b4d20 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSMenuIcon factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSMenuIconFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x25);
}
}   // namespace f4m_1404b4d20

// @f4 0x1429cfeb0
// `anonymous namespace'::`dynamic initializer for 'sMenuIconFactory''   bgsmenuicon.cpp:25
namespace f4m_1429cfec0 {
extern void* sMenuIconFactory_f;
extern void* DAT_142c90838[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sMenuIconFactory();
int atexit_f(void (*apFunc)());

void init_sMenuIconFactory()
{
	IFormFactory_RegisterFormFactory(0xa, &sMenuIconFactory_f);
	sMenuIconFactory_f = DAT_142c90838;
	atexit_f(destroy_sMenuIconFactory);
}
}   // namespace f4m_1429cfec0
