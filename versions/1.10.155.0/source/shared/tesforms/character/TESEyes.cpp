#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <string.h>
#include "TESObjectREFR.h"
#include <stddef.h>

// @f4 0x1405a3bf0
// TESEyes::TESEyes   teseyes.cpp:34
namespace f4m_1405a3c00 {
uint64_t TESForm_ctor();
uint64_t BGSLocalizedString_ctor(uint64_t);
uint64_t TESTexture_ctor(uint64_t);

extern unsigned char DAT_142c4c1b8[];
extern unsigned char DAT_142cb8728[];
extern unsigned char DAT_142cb8988[];
extern unsigned char DAT_142cb89d8[];

uint64_t TESEyes_ctor(uint64_t arg1)
{
    TESForm_ctor();
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142c4c1b8);
    BGSLocalizedString_ctor(arg1 + 0x28);
    TESTexture_ctor(arg1 + 0x30);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb8728);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 16;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142cb8988);
    *reinterpret_cast<uint8_t*>(arg1 + 0x40) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(DAT_142cb89d8);
    return arg1;
}
}   // namespace f4m_1405a3c00

// @f4 0x1405a3c60
// TESEyes::~TESEyes   teseyes.cpp:43
namespace f4m_1405a3c70 {
struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	Member28 k28;
	void** pVtable30;
};
extern void* DAT_142cb8728[];
extern void* DAT_142cb8988[];
extern void* DAT_142cb89d8[];
void TESTexture_dtor(void* apThis);
void BSFixedStringCS_dtor(void* apThis);
extern void* DAT_142c4bf38[];
void TESForm_dtor(Object* apThis);

void TESEyes_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cb8728;
	apThis->pVtable20 = DAT_142cb8988;
	apThis->pVtable30 = DAT_142cb89d8;
	TESTexture_dtor(&apThis->pVtable30);
	BSFixedStringCS_dtor(&apThis->k28);
	apThis->pVtable20 = DAT_142c4bf38;
	TESForm_dtor(apThis);
}
}   // namespace f4m_1405a3c70

// @f4 0x1405a3cc0
// TESEyes::InitializeData   teseyes.cpp:49
namespace f4m_1405a3cd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void TESEyes_InitializeData(UnkObject* self) {
    self->unk40 = 0;
}
}   // namespace f4m_1405a3cd0

// @f4 0x1405a3cd0
// TESEyes::Load   teseyes.cpp:61
namespace f4m_1405a3ce0 {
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
    CHUNK_ICON = 0x4E4F4349,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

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

class TESFullName
{
public:
    virtual ~TESFullName();
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads ICON

    uint8_t pad08[0x10 - 0x08];
};

class TESEyes : public TESForm, public TESFullName, public TESTexture
{
public:
    bool Load(TESFile* file);

    uint8_t m_flags;    // 40
};

// src: RTTI (TESEyes vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESEyes::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0x10)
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
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->TESFullName_LoadFullNameChunk(file);
            break;
        case CHUNK_ICON:
            static_cast<TESTexture*>(this)->TESTexture_LoadTextureChunk(file);
            break;
        case CHUNK_DATA:
            file->TESFile_GetChunkData(&m_flags, sizeof(m_flags));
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
    return true;
}
}   // namespace f4m_1405a3ce0

// @f4 0x1405a3fd0
// ConcreteFormFactory<TESEyes,16>::ConcreteFormFactory<TESEyes,16>   tesform.h:206
namespace f4m_1405a3fe0 {
class TESForm;
class TESEyes;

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
ConcreteFormFactory<TESEyes, 16>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(16, this);
}
}   // namespace f4m_1405a3fe0

// @f4 0x1405a4040
// ConcreteFormFactory<TESEyes,16>::~ConcreteFormFactory<TESEyes,16>   tesform.h:207
namespace f4m_1405a4050 {
class TESForm;
class TESEyes;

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
ConcreteFormFactory<TESEyes, 16>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(16);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1405a4050

// @f4 0x1405a40b0
// ConcreteFormFactory<TESEyes,16>::`scalar deleting destructor'
namespace f4m_1405a40c0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cb8a38[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESEyes; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESEyes(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8a38;
    IFormFactory_UnregisterFormFactory(16);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a40c0

// @f4 0x1405a4120
// ConcreteObjectFormFactory<TESEyes,16,51,9>::`scalar deleting destructor'
namespace f4m_1405a4130 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cb8a38[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESEyes; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESEyes(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8a38;
    IFormFactory_UnregisterFormFactory(16);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a4130

// @f4 0x1405a4190
// TESEyes::`scalar deleting destructor'
namespace f4m_1405a41a0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// TESEyes (src: RTTI)
struct TESEyes {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtableTESTexture;
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const DAT_142c4bf38[];
// src: RTTI vtable ??_7TESEyes@@6B@
extern const void* const DAT_142cb8728[];
// src: RTTI vtable ??_7TESEyes@@6BTESFullName@@@
extern const void* const DAT_142cb8988[];
// src: RTTI vtable ??_7TESEyes@@6BTESTexture@@@
extern const void* const DAT_142cb89d8[];
void TESTexture_dtor(void* object);
void BSFixedStringCS_dtor(void* object);
void TESForm_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESEyes vtable)
TESEyes* TESEyes_ScalarDeletingDestructor(TESEyes* object, uint32_t flags)
{
    object->vtable = DAT_142cb8728;
    object->vtableTESFullName = DAT_142cb8988;
    object->vtableTESTexture = DAT_142cb89d8;
    TESTexture_dtor(&object->vtableTESTexture);
    BSFixedStringCS_dtor(object->member28);
    object->vtableTESFullName = DAT_142c4bf38;
    TESForm_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405a41a0

// @f4 0x1405a4230
// ConcreteFormFactory<TESEyes,16>::Create   tesform.h:210
namespace f4m_1405a4240 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void TESEyes_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ConcreteFormFactory_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 72, 0, 0);
    if (result != 0) {
        TESEyes_ctor(result);
    }
}
}   // namespace f4m_1405a4240

// @f4 0x1405a4280
// ConcreteFormFactory<TESEyes,16>::GetFormID   tesform.h:219
namespace f4m_1405a4290 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESEyes;

const ENUM_FORM_ID kEYES = static_cast<ENUM_FORM_ID>(0x10);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESEyes, kEYES>*)
{
    return kEYES;
}
}   // namespace f4m_1405a4290

// @f4 0x1405a4290
// ConcreteFormFactory<TESEyes,16>::GetFormName   tesform.h:215
namespace f4m_1405a42a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a42a0

// @f4 0x1405a42a0
// ConcreteObjectFormFactory<TESEyes,16,51,9>::GetObjectCategory   tesform.h:235
namespace f4m_1405a42b0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESEyes;

const OBJECT_CATEGORY_TYPE kTESEyesObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(9);
typedef ConcreteObjectFormFactory<
    TESEyes, static_cast<ENUM_FORM_ID>(0x10),
    static_cast<OBJECT_TYPE>(51), kTESEyesObjectCategory> TESEyesObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESEyesObjectFactory*)
{
    return kTESEyesObjectCategory;
}
}   // namespace f4m_1405a42b0

// @f4 0x1405a42b0
// ConcreteObjectFormFactory<TESEyes,16,51,9>::GetObjectName   tesform.h:233
namespace f4m_1405a42c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a42c0

// @f4 0x1405a42c0
// ConcreteObjectFormFactory<TESEyes,16,51,9>::GetObjectType   tesform.h:234
namespace f4m_1405a42d0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESEyes;

const OBJECT_TYPE kTESEyesObjectType = static_cast<OBJECT_TYPE>(51);
typedef ConcreteObjectFormFactory<
    TESEyes, static_cast<ENUM_FORM_ID>(0x10),
    kTESEyesObjectType, static_cast<OBJECT_CATEGORY_TYPE>(9)> TESEyesObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESEyesObjectFactory*)
{
    return kTESEyesObjectType;
}
}   // namespace f4m_1405a42d0

// @f4 0x1429d5980
// `anonymous namespace'::`dynamic initializer for 'sEyesFactory''   teseyes.cpp:27
namespace f4m_1429d5990 {
extern void* sEyesFactory_f;
extern void* DAT_142cb8a88[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sEyesFactory();
int atexit_f(void (*apFunc)());

void init_sEyesFactory()
{
	IFormFactory_RegisterFormFactory(0x10, &sEyesFactory_f);
	sEyesFactory_f = DAT_142cb8a88;
	atexit_f(destroy_sEyesFactory);
}
}   // namespace f4m_1429d5990
