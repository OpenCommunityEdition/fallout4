#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405a1260
// BGSVoiceType::BGSVoiceType   bgsvoicetype.cpp:43
namespace f4m_1405a1270 {
extern uint8_t DAT_142cb7e18[];
void TESForm_ctor();

uint64_t * BGSVoiceType_ctor(uint64_t *argument1)

{
  TESForm_ctor();
  *argument1 = (uint64_t)DAT_142cb7e18;
  argument1[5] = 0;
  *(uint32_t *)(argument1 + 6) = 0;
  *(uint8_t *)(argument1 + 4) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0x65;
  return argument1;
}
}   // namespace f4m_1405a1270

// @f4 0x1405a12a0
// BGSVoiceType::~BGSVoiceType   bgsvoicetype.cpp:50
namespace f4m_1405a12b0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cb7e18[];
void TESForm_ClearData();
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_dtor(Object*);

void BGSVoiceType_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cb7e18;
	TESForm_ClearData();
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u28 = 0;
	}
	TESForm_dtor(apThis);
}
}   // namespace f4m_1405a12b0

// @f4 0x1405a1320
// BGSVoiceType::Load   bgsvoicetype.cpp:60
namespace f4m_1405a1330 {
struct PluginFile
{
    int32_t lastError;
    PluginFile* parent;
    unsigned long long map00,map08,map10,map18,map20,map28;
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};


extern __declspec(thread) int etMemContextS;
struct AllocationContext{int previous;void Enter(int n){previous=etMemContextS;etMemContextS=n;}void Leave(){etMemContextS=previous;}};
struct ScratchChunk{void* data;};void MemoryManager_AutoScrapBuffer_ctor(ScratchChunk*,uint64_t,uint64_t);void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
struct VoiceData{void* owner;void* location;unsigned char rank,minimum,flags,maximum;};
struct Voice{void** dispatch;unsigned long long unk08,unk10,unk18;VoiceData data;bool BGSVoiceType_Load(PluginFile*);};
unsigned TESFile_GetTESForm(PluginFile*);void TESForm_LoadForm(Voice*,PluginFile*);void TESForm_SetInitialized(Voice*,bool);int TESFile_GetTESChunk(PluginFile*);bool TESFile_NextChunk(PluginFile*);bool TESFile_GetChunkData(PluginFile*,void*,unsigned);void TESForm_LoadVMData(Voice*,PluginFile*);void TESForm_LoadSoundTagComponent(Voice*,PluginFile*);void TESFile_GetChunkDataStructStream(PluginFile*,VoiceData*);void Template_Items_Load(void*,PluginFile*);
// src: PC_PDB_2019 0x1405a1330
bool Voice::BGSVoiceType_Load(PluginFile* file){
 if(TESFile_GetTESForm(file)!=0x65)return false;TESForm_LoadForm(this,file);int chunk=TESFile_GetTESChunk(file);
 typedef void(*Read)(Voice*,PluginFile*);typedef void(*Name)(Voice*,const char*);typedef void*(*Template)(Voice*);
 while(chunk){switch(chunk){
 case 0x44414d56:TESForm_LoadVMData(this,file);break;
 case 0x444e424f:reinterpret_cast<Read>(dispatch[43])(this,file);break;
 case 0x44494445:{AllocationContext context;context.Enter(98);ScratchChunk text;MemoryManager_AutoScrapBuffer_ctor(&text,file->chunkSize,8);char* name=(char*)text.data;TESFile_GetChunkData(file,name,file->chunkSize);reinterpret_cast<Name>(dispatch[59])(this,name);MemoryManager_AutoScrapBuffer_dtor(&text);context.Leave();break;}
 case 0x4d414e44:TESFile_GetChunkData(file,&data,1);break;
 case 0x4554424f:case 0x4c4d424f:case 0x544c424f:{void* t=reinterpret_cast<Template>(dispatch[68])(this);if(t)Template_Items_Load(t,file);break;}
 case 0x50435453:TESForm_LoadSoundTagComponent(this,file);break;
 case 0x4e525450:reinterpret_cast<Read>(dispatch[45])(this,file);break;
 }if(!TESFile_NextChunk(file))break;chunk=TESFile_GetTESChunk(file);}TESForm_SetInitialized(this,true);return true;
}
}   // namespace f4m_1405a1330

// @f4 0x1405a1530
// BGSVoiceType::QDefaultVoiceType   bgsvoicetype.cpp:37
namespace f4m_1405a1540 {
extern "C" {
    extern void* DAT_1459dab90;
    extern void* DAT_1459dabc8;
}

extern "C" void* BGSVoiceType_QDefaultVoiceType(uint32_t input)
{
    void* result = DAT_1459dab90;

    if (input == 0)
    {
        result = DAT_1459dabc8;
    }

    return result;
}
}   // namespace f4m_1405a1540

// @f4 0x1405a1550
// ConcreteFormFactory<BGSVoiceType,101>::ConcreteFormFactory<BGSVoiceType,101>   tesform.h:206
namespace f4m_1405a1560 {
class TESForm;
class BGSVoiceType;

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
ConcreteFormFactory<BGSVoiceType, 101>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(101, this);
}
}   // namespace f4m_1405a1560

// @f4 0x1405a15c0
// ConcreteFormFactory<BGSVoiceType,101>::~ConcreteFormFactory<BGSVoiceType,101>   tesform.h:207
namespace f4m_1405a15d0 {
class TESForm;
class BGSVoiceType;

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
ConcreteFormFactory<BGSVoiceType, 101>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(101);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1405a15d0

// @f4 0x1405a1620
// ConcreteFormFactory<BGSVoiceType,101>::`scalar deleting destructor'
namespace f4m_1405a1630 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cb8078[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSVoiceType; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSVoiceType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8078;
    IFormFactory_UnregisterFormFactory(101);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a1630

// @f4 0x1405a1690
// ConcreteObjectFormFactory<BGSVoiceType,101,48,5>::`scalar deleting destructor'
namespace f4m_1405a16a0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cb8078[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSVoiceType; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSVoiceType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb8078;
    IFormFactory_UnregisterFormFactory(101);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a16a0

// @f4 0x1405a1700
// BGSVoiceType::`scalar deleting destructor'
namespace f4m_1405a1710 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSVoiceType_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSVoiceType_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSVoiceType_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405a1710

// @f4 0x1405a1760
// ConcreteFormFactory<BGSVoiceType,101>::Create   tesform.h:210
namespace f4m_1405a1770 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

template<class Char, int N> class DynamicMemoryManagementPol {};
template<class Char, int N, template<class, int> class Policy>
class BSStringT : public Policy<Char, N> {
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

class BGSVoiceType : public TESForm {
    unsigned char Data;
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
public:
    BGSVoiceType() { formType = 101; Data = 0; }
    virtual ~BGSVoiceType();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1405a1770
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSVoiceType, 101>::Create();
}   // namespace f4m_1405a1770

// @f4 0x1405a17e0
// BGSVoiceType::GetFormEditorID   bgsvoicetype.h:68
namespace f4m_1405a17f0 {
extern const char DAT_142c4bb83[]; // ""

// Reasoned: the name at 0x28, or "" when there is none.
struct FUN_1405a17f0_Object
{
    const char* BGSVoiceType_GetFormEditorID() const;

    uint8_t     unk00[0x28];
    const char* name; // 0x28
};

const char* FUN_1405a17f0_Object::BGSVoiceType_GetFormEditorID() const
{
    return (uintptr_t)name >= 1 ? name : DAT_142c4bb83;
}
}   // namespace f4m_1405a17f0

// @f4 0x1405a1800
// ConcreteFormFactory<BGSVoiceType,101>::GetFormID   tesform.h:219
namespace f4m_1405a1810 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSVoiceType;

const ENUM_FORM_ID kVTYP = static_cast<ENUM_FORM_ID>(0x65);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSVoiceType, kVTYP>*)
{
    return kVTYP;
}
}   // namespace f4m_1405a1810

// @f4 0x1405a1810
// ConcreteFormFactory<BGSVoiceType,101>::GetFormName   tesform.h:215
namespace f4m_1405a1820 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a1820

// @f4 0x1405a1820
// ConcreteObjectFormFactory<BGSVoiceType,101,48,5>::GetObjectCategory   tesform.h:235
namespace f4m_1405a1830 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSVoiceType;

const OBJECT_CATEGORY_TYPE kBGSVoiceTypeObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSVoiceType, static_cast<ENUM_FORM_ID>(0x65),
    static_cast<OBJECT_TYPE>(48), kBGSVoiceTypeObjectCategory> BGSVoiceTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSVoiceTypeObjectFactory*)
{
    return kBGSVoiceTypeObjectCategory;
}
}   // namespace f4m_1405a1830

// @f4 0x1405a1830
// ConcreteObjectFormFactory<BGSVoiceType,101,48,5>::GetObjectName   tesform.h:233
namespace f4m_1405a1840 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405a1840

// @f4 0x1405a1840
// ConcreteObjectFormFactory<BGSVoiceType,101,48,5>::GetObjectType   tesform.h:234
namespace f4m_1405a1850 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSVoiceType;

const OBJECT_TYPE kBGSVoiceTypeObjectType = static_cast<OBJECT_TYPE>(48);
typedef ConcreteObjectFormFactory<
    BGSVoiceType, static_cast<ENUM_FORM_ID>(0x65),
    kBGSVoiceTypeObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSVoiceTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSVoiceTypeObjectFactory*)
{
    return kBGSVoiceTypeObjectType;
}
}   // namespace f4m_1405a1850

// @f4 0x1405a1850
// BGSVoiceType::SetFormEditorID   bgsvoicetype.h:65
namespace f4m_1405a1860 {
// Sets a voice type's editor ID: the string takes a copy of the text (its length measured).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h and BSStringT.h.
template <class CharT>
class BSStringT
{
public:
    void BSStringT_Set(const CharT* string, uint32_t length);   // copies the text; a length of 0 measures it

    CharT* _data;
    uint16_t _size;
    uint16_t _capacity;
};

// src: RTTI (BGSVoiceType)
class BGSVoiceType
{
public:
    virtual ~BGSVoiceType();
    bool BGSVoiceType_SetFormEditorID(const char* editorID);   // SetFormEditorID (src: CommonLibF4 TESForms.h, slot 0x3B)

    unsigned char unknown008[0x20];
    BSStringT<char> formEditorID;
};

bool BGSVoiceType::BGSVoiceType_SetFormEditorID(const char* editorID)
{
    formEditorID.BSStringT_Set(editorID, 0);
    return true;
}
}   // namespace f4m_1405a1860

// @f4 0x1429d5660
// `dynamic initializer for 'DefaultFemaleVoice''   bgsvoicetype.cpp:32
namespace f4m_1429d5670 {
extern unsigned char DefaultFemaleVoice_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_DefaultFemaleVoice();

void init_DefaultFemaleVoice()
{
    BGSDefaultObject_ctor(DefaultFemaleVoice_f, "DefaultFemaleVoice_DO", 0x65, "Default female voice type.");
    atexit_f(destroy_DefaultFemaleVoice);
}
}   // namespace f4m_1429d5670

// @f4 0x1429d56a0
// `dynamic initializer for 'DefaultMaleVoice''   bgsvoicetype.cpp:33
namespace f4m_1429d56b0 {
extern unsigned char DefaultMaleVoice_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_DefaultMaleVoice();

void init_DefaultMaleVoice()
{
    BGSDefaultObject_ctor(DefaultMaleVoice_f, "DefaultMaleVoice_DO", 0x65, "Default male voice type.");
    atexit_f(destroy_DefaultMaleVoice);
}
}   // namespace f4m_1429d56b0

// @f4 0x1429d56e0
// `anonymous namespace'::`dynamic initializer for 'sVoiceTypeFactory''   bgsvoicetype.cpp:28
namespace f4m_1429d56f0 {
extern void* sVoiceTypeFactory_f;
extern void* DAT_142cb80c8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sVoiceTypeFactory();
int atexit_f(void (*apFunc)());

void init_sVoiceTypeFactory()
{
	IFormFactory_RegisterFormFactory(0x65, &sVoiceTypeFactory_f);
	sVoiceTypeFactory_f = DAT_142cb80c8;
	atexit_f(destroy_sVoiceTypeFactory);
}
}   // namespace f4m_1429d56f0

// @f4 0x142b6e0f0
// `dynamic atexit destructor for 'DefaultFemaleVoice''
namespace f4m_142b6e100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultFemaleVoice_f;
void BGSDefaultObject_dtor(void *object);

void destroy_DefaultFemaleVoice() { BGSDefaultObject_dtor(&DefaultFemaleVoice_f); }
}   // namespace f4m_142b6e100

// @f4 0x142b6e100
// `dynamic atexit destructor for 'DefaultMaleVoice''
namespace f4m_142b6e110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultMaleVoice_f;
void BGSDefaultObject_dtor(void *object);

void destroy_DefaultMaleVoice() { BGSDefaultObject_dtor(&DefaultMaleVoice_f); }
}   // namespace f4m_142b6e110
