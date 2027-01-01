#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1402a25b0
// BGSAttractionRule::BGSAttractionRule   bgsattractionrule.cpp:28
namespace f4m_1402a25c0 {
extern "C" void* DAT_142c6a778;
extern "C" void TESForm_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void TESForm_InitializeData(void* self);
extern "C" void TESForm_SetInitialized(void* self, bool flag);

struct BGSAttractionRule_1402a25c0 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    void* unk20;
    uint32_t unk28;
    uint16_t unk2c;
    uint8_t unk2e[0x2];
    uint8_t unk30[0x10];
};

extern "C" BGSAttractionRule_1402a25c0* BGSAttractionRule_ctor(BGSAttractionRule_1402a25c0* self)
{
    TESForm_ctor(self);
    self->vtable = &DAT_142c6a778;
    self->unk20 = nullptr;
    self->unk28 = 0;
    self->unk2c = 0;
    BSFixedString_ctor(self->unk30);
    self->unk1a = 0x97;
    TESForm_InitializeData(self);
    TESForm_SetInitialized(self, true);
    return self;
}
}   // namespace f4m_1402a25c0

// @f4 0x1402a2610
// BGSAttractionRule::~BGSAttractionRule   bgsattractionrule.cpp:36
namespace f4m_1402a2620 {
uint64_t TESForm_ClearData();
uint64_t BSFixedString_dtor(uint64_t);
uint64_t TESForm_dtor(uint64_t);

extern unsigned char DAT_142c6a778[];

uint64_t BGSAttractionRule_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6a778);
    TESForm_ClearData();
    BSFixedString_dtor(arg1 + 0x30);
    return TESForm_dtor(arg1);
}
}   // namespace f4m_1402a2620

// @f4 0x1402a2650
// BGSAttractionRule::InitializeData   bgsattractionrule.cpp:42
namespace f4m_1402a2660 {
void TESForm_InitializeData();

void BGSAttractionRule_InitializeData(void)
{
    TESForm_InitializeData();
    return;
}
}   // namespace f4m_1402a2660

// @f4 0x1402a2660
// BGSAttractionRule::ClearData   bgsattractionrule.cpp:56
namespace f4m_1402a2670 {
void TESForm_ClearData();

void BGSAttractionRule_ClearData(void)
{
    TESForm_ClearData();
    return;
}
}   // namespace f4m_1402a2670

// @f4 0x1402a2670
// BGSAttractionRule::Load   bgsattractionrule.cpp:65
namespace f4m_1402a2680 {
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
    CHUNK_AORD = 0x44524F41,
    CHUNK_AOR2 = 0x32524F41,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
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

struct OldAttractionRuleData
{
    float m_radius;
    float m_minDelay;
    float m_maxDelay;
};

struct AttractionRuleData
{
    float m_radius;         // 20
    float m_minDelay;       // 24
    float m_maxDelay;       // 28
    bool m_requiresLineOfSight; // 2c
};

class BGSAttractionRule : public TESForm
{
public:
    bool Load(TESFile* file);

    AttractionRuleData m_data;  // 20
};

// src: RTTI (BGSAttractionRule vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSAttractionRule::Load(TESFile* file)
{
    FormTypeScope scope(0x62);
    TESForm_LoadForm(file);
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope editorScope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            editorScope.Restore();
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
        case CHUNK_AORD: {
            OldAttractionRuleData old;
            old.m_radius = 0.0f;
            old.m_minDelay = 0.0f;
            old.m_maxDelay = 0.0f;
            file->TESFile_GetChunkData(&old, sizeof(old));
            m_data.m_radius = old.m_radius;
            m_data.m_maxDelay = old.m_maxDelay;
            m_data.m_requiresLineOfSight = false;
            m_data.m_minDelay = old.m_minDelay;
            break;
        }
        case CHUNK_AOR2:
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
    TESForm_SetInitialized(true);
    scope.Restore();
    return true;
}
}   // namespace f4m_1402a2680

// @f4 0x1402a28b0
// ConcreteFormFactory<BGSAttractionRule,151>::ConcreteFormFactory<BGSAttractionRule,151>   tesform.h:206
namespace f4m_1402a28c0 {
extern const unsigned char DAT_142c6a9d8[];
extern "C" void IFormFactory_RegisterFormFactory(unsigned char formType, void* factory);

// ConcreteFormFactory<BGSAttractionRule,151>  // src: PDB 1.10.155
struct ConcreteFormFactory
{
    const unsigned char* vftable; // 0x00  // src: PDB 1.10.155
    const char* pName;            // 0x08  // src: PDB 1.10.155
};

// ConcreteFormFactory<BGSAttractionRule,151>::ConcreteFormFactory  // src: PDB 1.10.155
ConcreteFormFactory* ConcreteFormFactory_ctor(ConcreteFormFactory* self, const char* apName)
{
    self->pName = apName;
    self->vftable = DAT_142c6a9d8;
    IFormFactory_RegisterFormFactory(0x97, self);
    return self;
}
}   // namespace f4m_1402a28c0

// @f4 0x1402a2940
// ConcreteFormFactory<BGSAttractionRule,151>::~ConcreteFormFactory<BGSAttractionRule,151>   tesform.h:207
namespace f4m_1402a2950 {
class TESForm;
class BGSAttractionRule;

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
ConcreteFormFactory<BGSAttractionRule, 151>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(151);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1402a2950

// @f4 0x1402a29a0
// ConcreteFormFactory<BGSAttractionRule,151>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402a29b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAttractionRule;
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

ConcreteFormFactory<BGSAttractionRule, 151>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSAttractionRule, 151>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAttractionRule, 151>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402a29b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402a2a10
// ConcreteObjectFormFactory<BGSAttractionRule,151,120,4>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402a2a20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAttractionRule;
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

ConcreteFormFactory<BGSAttractionRule, 151>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSAttractionRule, 151>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAttractionRule, 151>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402a2a20
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402a2a80
// BGSAttractionRule::`scalar deleting destructor'
namespace f4m_1402a2a90 {
struct MemoryManager;
struct BGSAttractionRule;
struct InternedString;

extern const void* DAT_142c6a778[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void TESForm_ClearData(BGSAttractionRule* rule);
void BSFixedString_dtor(InternedString* text);
void TESForm_dtor(BGSAttractionRule* rule);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct BGSAttractionRule
{
    static const size_t NameOffset = 0x30;

    const void* const* vtable;

    InternedString* GetNameStorage()
    {
        char* storage = reinterpret_cast<char*>(this);
        return reinterpret_cast<InternedString*>(storage + NameOffset);
    }

    BGSAttractionRule* BGSAttractionRule_scalar_deleting_destructor(uint32_t destructionFlags);
};

BGSAttractionRule* BGSAttractionRule::BGSAttractionRule_scalar_deleting_destructor(uint32_t destructionFlags)
{
    vtable = DAT_142c6a778;
    TESForm_ClearData(this);
    BSFixedString_dtor(GetNameStorage());
    TESForm_dtor(this);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1402a2a90

// @f4 0x1402a2af0
// ConcreteFormFactory<BGSAttractionRule,151>::Create   tesform.h:210
namespace f4m_1402a2b00 {
struct Result1;

struct Member30_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned int u28;
	unsigned short u2c;
	char pad2e[0x2];
	Member30_Result1 k30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c6a778[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);
void BSFixedString_ctor(void*);
void TESForm_InitializeData(Result1*);
void TESForm_SetInitialized(Result1*, unsigned char);

Result1* ConcreteFormFactory_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->pVtable = DAT_142c6a778;
	r1->u20 = 0;
	r1->u28 = 0;
	r1->u2c = 0;
	BSFixedString_ctor(&r1->k30);
	r1->u1a = 0x97;
	TESForm_InitializeData(r1);
	TESForm_SetInitialized(r1, 1);
	return r1;
	}
	return r1;
}
}   // namespace f4m_1402a2b00

// @f4 0x1402a2b80
// BGSAttractionRule::GetFormEditorID   bgsattractionrule.h:71
namespace f4m_1402a2b90 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void* BSFixedString_QString(void*);

void BGSAttractionRule_GetFormEditorID(Object* apArg1)
{
    BSFixedString_QString(&apArg1->m30);
}
}   // namespace f4m_1402a2b90

// @f4 0x1402a2b90
// ConcreteFormFactory<BGSAttractionRule,151>::GetFormID   tesform.h:219
namespace f4m_1402a2ba0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAttractionRule factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAttractionRuleFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x97);
}
}   // namespace f4m_1402a2ba0

// @f4 0x1402a2ba0
// ConcreteFormFactory<BGSAttractionRule,151>::GetFormName   tesform.h:215
namespace f4m_1402a2bb0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402a2bb0

// @f4 0x1402a2bb0
// ConcreteObjectFormFactory<BGSAttractionRule,151,120,4>::GetObjectCategory   tesform.h:235
namespace f4m_1402a2bc0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAttractionRule factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAttractionRuleFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402a2bc0

// @f4 0x1402a2bc0
// ConcreteObjectFormFactory<BGSAttractionRule,151,120,4>::GetObjectName   tesform.h:233
namespace f4m_1402a2bd0 {
struct Object_1402a2bd0
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteObjectFormFactory_GetObjectName(const Object_1402a2bd0* object)
{
    return object->value;
}
}   // namespace f4m_1402a2bd0

// @f4 0x1402a2bd0
// ConcreteObjectFormFactory<BGSAttractionRule,151,120,4>::GetObjectType   tesform.h:234
namespace f4m_1402a2be0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSAttractionRule factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSAttractionRuleFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x78);
}
}   // namespace f4m_1402a2be0

// @f4 0x1429bf930
// `anonymous namespace'::`dynamic initializer for 'sAttractionRuleFactory''   bgsattractionrule.cpp:23
namespace f4m_1429bf940 {
extern void* sAttractionRuleFactory_f;
extern void* DAT_142c6aa28[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sAttractionRuleFactory();
int atexit_f(void (*apFunc)());

void init_sAttractionRuleFactory()
{
	IFormFactory_RegisterFormFactory(0x97, &sAttractionRuleFactory_f);
	sAttractionRuleFactory_f = DAT_142c6aa28;
	atexit_f(destroy_sAttractionRuleFactory);
}
}   // namespace f4m_1429bf940
