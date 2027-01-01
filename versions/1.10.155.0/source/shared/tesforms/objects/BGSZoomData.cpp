#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x140309aa0
// BGSZoomData::BGSZoomData   bgszoomdata.cpp:66
namespace f4m_140309ab0 {
extern "C" void TESForm_ctor(void* self);
extern "C" void* DAT_142c745f8;

struct BGSZoomData_140309ab0 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" BGSZoomData_140309ab0* BGSZoomData_ctor(BGSZoomData_140309ab0* self)
{
    TESForm_ctor(self);
    self->vtable = &DAT_142c745f8;
    self->unk20 = 0x3F800000;
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk1a = 0x92;
    return self;
}
}   // namespace f4m_140309ab0

// @f4 0x140309af0
// BGSZoomData::BGSZoomData   bgszoomdata.cpp:71
namespace f4m_140309b00 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned __int64 u38;
};

struct Arg1
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned __int64 u38;
};

extern void* DAT_142c745f8[];
void TESForm_ctor();

Object* BGSZoomData_ctor_2(Object* apThis, Arg1* apArg1)
{
	TESForm_ctor();
	apThis->pVtable = DAT_142c745f8;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	apThis->u2c = apArg1->u2c;
	apThis->u30 = apArg1->u30;
	apThis->u34 = apArg1->u34;
	apThis->u38 = apArg1->u38;
	apThis->u1a = 0x92;
	return apThis;
}
}   // namespace f4m_140309b00

// @f4 0x140309b60
// BGSZoomData::InitializeData   bgszoomdata.cpp:90
namespace f4m_140309b70 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void BGSZoomData_InitializeData(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_140309b70

// @f4 0x140309b70
// BGSZoomData::InitItemImpl   bgszoomdata.cpp:77
namespace f4m_140309b80 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cfb18[];
extern unsigned char DAT_1436cb140[];

void BGSZoomData_InitItemImpl(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    outputValue1 = value2;
    if (value2 == 0) {
        return;
    }
    const uint64_t callResult1 = TESForm_GetFile(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult1);
    const uint32_t value6 = outputValue1;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value6);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cfb18), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = callResult4;
    return;
}
}   // namespace f4m_140309b80

// @f4 0x140309be0
// BGSZoomData::ClearData   bgszoomdata.cpp:95
namespace f4m_140309bf0 {
struct DefaultZoomParameters {
  uint64_t packedFovAndOffset;
  uint64_t packedOffsets;
  uint64_t packedAngles;
  DefaultZoomParameters()
      : packedFovAndOffset(0x3F800000), packedOffsets(0), packedAngles(0) {}
};
// src: RTTI for BGSZoomData, reasoned reset through in-place construction.
void ResetDefaultZoomParameters(void *component) {
  uint8_t *data = static_cast<uint8_t *>(component);
  *reinterpret_cast<void **>(data + 0x38) = 0;
  new (data + 0x20) DefaultZoomParameters();
}
}   // namespace f4m_140309bf0

// @f4 0x140309c10
// BGSZoomData::Load   bgszoomdata.cpp:103
namespace f4m_140309c20 {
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
    CHUNK_GNAM = 0x4D414E47,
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

class TESImageSpaceModifier;

// src: PC_PDB_2019
class BGSZoomData : public TESForm
{
public:
    // src: PC_PDB_2019
    struct Data
    {
        float fFOVMult;             // 00
        uint32_t eOverlay;          // 04
        uint32_t iISModFormID;      // 08
        float CameraOffset[3];      // 0c
    };

    virtual bool Load(TESFile* file);

    Data ZoomData;                          // 20 GNAM
    TESImageSpaceModifier* pISMod;          // 38
};

// src: PC_PDB_2019 (BGSZoomData::Load)
bool BGSZoomData::Load(TESFile* file)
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
        case CHUNK_GNAM:
            file->TESFile_GetChunkData_2(&ZoomData, sizeof(ZoomData));
            pISMod = (TESImageSpaceModifier*)(uintptr_t)ZoomData.iISModFormID;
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
    return true;
}
}   // namespace f4m_140309c20

// @f4 0x140309df0
// BGSZoomData::Copy   bgszoomdata.cpp:129
namespace f4m_140309e00 {
extern "C" void TESForm_CopyAllComponents(void* self);

struct FUN_140309e00_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
};

extern "C" void BGSZoomData_Copy(FUN_140309e00_Struct* self, FUN_140309e00_Struct* other)
{
    if (other != nullptr) {
        self->unk20 = other->unk20;
        self->unk24 = other->unk24;
        self->unk28 = other->unk28;
        self->unk2c = other->unk2c;
        self->unk30 = other->unk30;
        self->unk34 = other->unk34;
        self->unk38 = other->unk38;
        TESForm_CopyAllComponents(self);
    }
}
}   // namespace f4m_140309e00

// @f4 0x140309e30
// BGSZoomData::Data::Data   bgszoomdata.cpp:28
namespace f4m_140309e40 {
// A scale of one followed by three cleared words.
struct ScaleBlock140309e40 {
    ScaleBlock140309e40();

    float scale;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

ScaleBlock140309e40::ScaleBlock140309e40() : scale(1.0f), unk04(0), unk08(0), unk10(0)
{
}
}   // namespace f4m_140309e40

// @f4 0x140309e50
// BGSZoomData::Data::Data   bgszoomdata.cpp:32
namespace f4m_140309e60 {
struct DataBlock
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" DataBlock* BGSZoomData_Data_ctor(DataBlock* dest, DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;

    return dest;
}
}   // namespace f4m_140309e60

// @f4 0x140309e80
// BGSZoomData::Data::operator=   bgszoomdata.cpp:37
namespace f4m_140309e90 {
struct DataBlock
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" DataBlock* BGSZoomData_Data_op_assign(DataBlock* dest, DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;

    return dest;
}
}   // namespace f4m_140309e90

// @f4 0x140309eb0
// BGSZoomData::Data::~Data   bgszoomdata.cpp:61
namespace f4m_140309ec0 {
// Does nothing (an empty override or callback).
void BGSZoomData_Data_dtor()
{
}
}   // namespace f4m_140309ec0

// @f4 0x140309ec0
// TESFile::GetChunkDataStruct<BGSZoomData::Data>   tesfile.h:628
namespace f4m_140309ed0 {
void TESFile_GetChunkData_2(void*, void*, int);

void TESFile_GetChunkDataStruct(void* apArg1, void* apArg2)
{
    TESFile_GetChunkData_2(apArg1, apArg2, 0x18);
}
}   // namespace f4m_140309ed0

// @f4 0x140309ed0
// ConcreteFormFactory<BGSZoomData,146>::ConcreteFormFactory<BGSZoomData,146>   tesform.h:206
namespace f4m_140309ee0 {
class TESForm;
class BGSZoomData;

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
ConcreteFormFactory<BGSZoomData, 146>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(146, this);
}
}   // namespace f4m_140309ee0

// @f4 0x140309f40
// ConcreteFormFactory<BGSZoomData,146>::~ConcreteFormFactory<BGSZoomData,146>   tesform.h:207
namespace f4m_140309f50 {
class TESForm;
class BGSZoomData;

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
ConcreteFormFactory<BGSZoomData, 146>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(146);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140309f50

// @f4 0x140309fb0
// ConcreteFormFactory<BGSZoomData,146>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140309fc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSZoomData;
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

ConcreteFormFactory<BGSZoomData, 146>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSZoomData, 146>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSZoomData, 146>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140309fc0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030a020
// ConcreteObjectFormFactory<BGSZoomData,146,113,4>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14030a030 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSZoomData;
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

ConcreteFormFactory<BGSZoomData, 146>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSZoomData, 146>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSZoomData, 146>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14030a030
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030a090
// BGSZoomData::`scalar deleting destructor'
namespace f4m_14030a0a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSZoomData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESForm_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14030a0a0

// @f4 0x14030a0f0
// BGSZoomData::Data::`scalar deleting destructor'
namespace f4m_14030a100 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSZoomData_Data_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_14030a100

// @f4 0x14030a140
// ConcreteFormFactory<BGSZoomData,146>::Create   tesform.h:210
namespace f4m_14030a150 {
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

struct NiPoint3 { float x, y, z; NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {} };
class TESImageSpaceModifier;

class BGSZoomData : public TESForm {
    struct Data {
        float fovMult;
        unsigned overlay, isModFormID;
        NiPoint3 cameraOffset;
        Data() : fovMult(1.0f), overlay(0), isModFormID(0), cameraOffset(0.0f, 0.0f, 0.0f) {}
    };
    Data zoomData;
    TESImageSpaceModifier* isMod;
public:
    BGSZoomData() : isMod(0) { formType = 146; }
    virtual ~BGSZoomData();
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

template<>
// src: PC_PDB_2019 0x14030a150
TESForm* ConcreteFormFactory<BGSZoomData, 146>::Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BGSZoomData), 0, false);
    return new (storage) BGSZoomData;
}
}   // namespace f4m_14030a150

// @f4 0x14030a1c0
// ConcreteFormFactory<BGSZoomData,146>::GetFormID   tesform.h:219
namespace f4m_14030a1d0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSZoomData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSZoomDataFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x92);
}
}   // namespace f4m_14030a1d0

// @f4 0x14030a1d0
// ConcreteFormFactory<BGSZoomData,146>::GetFormName   tesform.h:215
namespace f4m_14030a1e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14030a1e0

// @f4 0x14030a1e0
// ConcreteObjectFormFactory<BGSZoomData,146,113,4>::GetObjectCategory   tesform.h:235
namespace f4m_14030a1f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSZoomData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSZoomDataFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_14030a1f0

// @f4 0x14030a1f0
// ConcreteObjectFormFactory<BGSZoomData,146,113,4>::GetObjectName   tesform.h:233
namespace f4m_14030a200 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14030a200

// @f4 0x14030a200
// ConcreteObjectFormFactory<BGSZoomData,146,113,4>::GetObjectType   tesform.h:234
namespace f4m_14030a210 {
class BGSZoomData;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSZoomData, 146, 113, 4> {
public:
    virtual unsigned ConcreteObjectFormFactory_GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSZoomData, 146, 113, 4>::ConcreteObjectFormFactory_GetObjectType() const
{
    return 113;
}
}   // namespace f4m_14030a210

// @f4 0x1429c2ed0
// `anonymous namespace'::`dynamic initializer for 'sZoomDataFactory''   bgszoomdata.cpp:20
namespace f4m_1429c2ee0 {
extern void* sZoomDataFactory_f;
extern void* DAT_142c748a8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sZoomDataFactory();
int atexit_f(void (*apFunc)());

void init_sZoomDataFactory()
{
	IFormFactory_RegisterFormFactory(0x92, &sZoomDataFactory_f);
	sZoomDataFactory_f = DAT_142c748a8;
	atexit_f(destroy_sZoomDataFactory);
}
}   // namespace f4m_1429c2ee0
