#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x1402e6cf0
// BGSBendableSpline::BGSBendableSpline   bgsbendablespline.cpp:45
namespace f4m_1402e6d00 {
extern "C" {
extern const unsigned char DAT_142c6f2b8[];
extern float DAT_1436e1610;
extern float DAT_1436e1628;
extern float DAT_1436e1640;
extern float DAT_1436e1658;
extern float DAT_1436e1670;
}

struct VftableWriter
{
    const void** slot;
    explicit VftableWriter(const void** s) : slot(s)
    {
        *slot = DAT_142c6f2b8;
    }
};

struct FloatWriter
{
    float* slot;
    explicit FloatWriter(float* s) : slot(s)
    {
        *slot = DAT_1436e1670;
    }
};

struct TESBoundObject
{
    TESBoundObject();
};

struct BGSBendableSpline : TESBoundObject
{
    BGSBendableSpline();
};

// src: PC_PDB_2019 0x1402e6d00
BGSBendableSpline::BGSBendableSpline()
{
    VftableWriter writer((const void**)this);
    char* self = (char*)this;
    *(unsigned __int64*)(self + 0x6C) = 4;
    *(float*)(self + 0x68) = 1.0f;
    *(unsigned __int64*)(self + 0x74) = 0;
    *(float*)(self + 0x70) = DAT_1436e1610;
    *(float*)(self + 0x74) = DAT_1436e1628;
    *(float*)(self + 0x78) = DAT_1436e1640;
    *(float*)(self + 0x7C) = DAT_1436e1658;
    FloatWriter lastFloat((float*)(self + 0x80));
    *(void**)(self + 0x88) = nullptr;
    *(unsigned char*)(self + 0x1A) = 0x35;
}
}   // namespace f4m_1402e6d00

// @f4 0x1402e6da0
// BGSBendableSpline::Load   bgsbendablespline.cpp:56
namespace f4m_1402e6db0 {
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
    CHUNK_TNAM = 0x4D414E54,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(char* buffer);                             // reads the chunk as a string
    bool TESFile_GetChunkData_2(void* buffer, uint32_t size);             // reads the current chunk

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

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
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

// DNAM of a bendable spline.  src: reasoned name (0x1c bytes; plugins before form version 0x83 store the first
// 0x14 bytes only)
struct SplineData
{
    uint32_t m_values[0x1c / 4];
};

// src: RTTI (BGSBendableSpline)
class BGSBendableSpline : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    uint8_t pad20[0x68 - 0x20];
    SplineData m_data;              // 68 DNAM
    BGSTextureSet* m_textureSet;    // 88 TNAM
};

// src: symbol map (BGSBendableSpline::Load)
bool BGSBendableSpline::Load(TESFile* file)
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
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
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
            if (file->m_formVersion < 0x83)
                file->TESFile_GetChunkData_2(&m_data, 0x14);
            else
                file->TESFile_GetChunkData_2(&m_data, sizeof(m_data));
            break;
        case CHUNK_TNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_2(&formID, sizeof(formID));
            m_textureSet = (BGSTextureSet*)(uintptr_t)formID;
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
}   // namespace f4m_1402e6db0

// @f4 0x1402e6fd0
// BGSBendableSpline::InitItemImpl   bgsbendablespline.cpp:105
namespace f4m_1402e6fe0 {
class TESFile;
class BGSTextureSet;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
};

class BGSTextureSet : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);
void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

// src: RTTI (class name), virtual function slot 22
class BGSBendableSpline : public TESForm
{
public:
    void BGSBendableSpline_InitItemImpl();

    char pad08[0x88 - 0x08];
    union
    {
        uint32_t textureSetId;      // 0x88
        BGSTextureSet* textureSet;
    };
};

void BGSBendableSpline::BGSBendableSpline_InitItemImpl()
{
    if (textureSet)
    {
        uint32_t id = textureSetId;
        if (id)
        {
            AddCompileIndex(id, GetFile(-1));
            textureSet = dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(id));
        }
    }
    SetDwordBitAt10Mask8((uint32_t*)this, true);
}
}   // namespace f4m_1402e6fe0

// @f4 0x1402e7150
// TESForm::InitItemTT<BGSTextureSet,TESForm::DefaultFormIDResolver<BGSTextureSet> >   tesform.h:1165
namespace f4m_1402e7160 {
// src: PDB 1.10.155
class BGSTextureSet : public TESForm {
public:
    virtual ~BGSTextureSet();
};

struct TESFile; // src: PDB 1.10.155

// Callees // src: PDB 1.10.155
extern TESFile * __fastcall TESForm_GetFile(TESForm *apOwner, int32_t aIndex); // src: PDB 1.10.155 TESForm::GetFile
extern void __fastcall TESForm_AddCompileIndex(uint32_t *auiID, TESFile *apFile); // src: PDB 1.10.155 TESForm::AddCompileIndex
extern TESForm * __fastcall TESForm_GetFormByNumericID(uint32_t formID); // src: PDB 1.10.155 TESForm::GetFormByNumericID

// TESForm_InitItemTT // src: PDB 1.10.155 TESForm::InitItemTT<BGSTextureSet,TESForm::DefaultFormIDResolver<BGSTextureSet>>
bool TESForm_InitItemTT(BGSTextureSet **apData, uint32_t *auiID, TESForm *apOwner) {
    uint32_t formID = *(uint32_t *)apData;
    *auiID = formID;
    if (formID == 0 || apOwner == nullptr) {
        return true;
    }

    TESFile *file = TESForm_GetFile(apOwner, -1);
    TESForm_AddCompileIndex(auiID, file);
    TESForm *formByNumericID = TESForm_GetFormByNumericID(*auiID);
    if ((*apData = dynamic_cast<BGSTextureSet *>(formByNumericID)) != nullptr) {
        return true;
    }
    return false;
}
}   // namespace f4m_1402e7160

// @f4 0x1402e71d0
// ConcreteFormFactory<BGSBendableSpline,53>::ConcreteFormFactory<BGSBendableSpline,53>   tesform.h:206
namespace f4m_1402e71e0 {
class TESForm;
class BGSBendableSpline;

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
ConcreteFormFactory<BGSBendableSpline, 53>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(53, this);
}
}   // namespace f4m_1402e71e0

// @f4 0x1402e7240
// ConcreteFormFactory<BGSBendableSpline,53>::~ConcreteFormFactory<BGSBendableSpline,53>   tesform.h:207
namespace f4m_1402e7250 {
class TESForm;
class BGSBendableSpline;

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
ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(53);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402e7250

// @f4 0x1402e72a0
// TESForm::DefaultFormIDResolver<BGSTextureSet>::operator()   tesform.h:1147
namespace f4m_1402e72b0 {
// src: RTTI
class BGSTextureSet : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSTextureSet.
BGSTextureSet* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1402e72b0

// @f4 0x1402e72d0
// ConcreteFormFactory<BGSBendableSpline,53>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e72e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSBendableSpline;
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

ConcreteFormFactory<BGSBendableSpline, 53>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSBendableSpline, 53>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e72e0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e7340
// ConcreteObjectFormFactory<BGSBendableSpline,53,105,4>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e7350 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSBendableSpline;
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

ConcreteFormFactory<BGSBendableSpline, 53>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSBendableSpline, 53>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSBendableSpline, 53>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e7350
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e73b0
// BGSBendableSpline::`scalar deleting destructor'
namespace f4m_1402e73c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESBoundObject_dtor(void* object);

// src: RTTI (BGSBendableSpline, vtable slot 0 is its scalar deleting destructor)
class BGSBendableSpline
{
public:
	virtual ~BGSBendableSpline() { TESBoundObject_dtor(this); }

	void* BGSBendableSpline_scalar_deleting_destructor(unsigned int flags);
};

void* BGSBendableSpline::BGSBendableSpline_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSBendableSpline::~BGSBendableSpline();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1402e73c0

// @f4 0x1402e7410
// ConcreteFormFactory<BGSBendableSpline,53>::Create   tesform.h:210
namespace f4m_1402e7420 {
class MemoryManager;
class BGSBendableSpline;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSBendableSpline* BGSBendableSpline_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSBendableSpline, static_cast<ENUM_FORM_ID>(53)> {
public:
    virtual BGSBendableSpline* ConcreteFormFactory_Create();
};

// src: RTTI identifies the form factory specialization.
BGSBendableSpline* ConcreteFormFactory<BGSBendableSpline, static_cast<ENUM_FORM_ID>(53)>::ConcreteFormFactory_Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x90;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return BGSBendableSpline_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402e7420

// @f4 0x1402e7460
// ConcreteFormFactory<BGSBendableSpline,53>::GetFormID   tesform.h:219
namespace f4m_1402e7470 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSBendableSpline factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSBendableSplineFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x35);
}
}   // namespace f4m_1402e7470

// @f4 0x1402e7470
// ConcreteFormFactory<BGSBendableSpline,53>::GetFormName   tesform.h:215
namespace f4m_1402e7480 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e7480

// @f4 0x1402e7480
// ConcreteObjectFormFactory<BGSBendableSpline,53,105,4>::GetObjectCategory   tesform.h:235
namespace f4m_1402e7490 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSBendableSpline factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSBendableSplineFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402e7490

// @f4 0x1402e7490
// ConcreteObjectFormFactory<BGSBendableSpline,53,105,4>::GetObjectName   tesform.h:233
namespace f4m_1402e74a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e74a0

// @f4 0x1402e74a0
// ConcreteObjectFormFactory<BGSBendableSpline,53,105,4>::GetObjectType   tesform.h:234
namespace f4m_1402e74b0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSBendableSpline factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(105);
}
}   // namespace f4m_1402e74b0

// @f4 0x1429c11a0
// `anonymous namespace'::`dynamic initializer for 'sBendableSplineFactory''   bgsbendablespline.cpp:25
namespace f4m_1429c11b0 {
extern void* sBendableSplineFactory_f;
extern void* DAT_142c6f6f8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sBendableSplineFactory();
int atexit_f(void (*apFunc)());

void init_sBendableSplineFactory()
{
	IFormFactory_RegisterFormFactory(0x35, &sBendableSplineFactory_f);
	sBendableSplineFactory_f = DAT_142c6f6f8;
	atexit_f(destroy_sBendableSplineFactory);
}
}   // namespace f4m_1429c11b0
