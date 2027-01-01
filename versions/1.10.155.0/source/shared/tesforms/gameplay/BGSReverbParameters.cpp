#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include <stdlib.h>

// @f4 0x1404bc6e0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1404bc6f0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1404bc6f0

// @f4 0x1404bc740
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1404bc750 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1404bc750

// @f4 0x1404bc780
// BGSReverbParameters::BGSReverbParameters   bgsreverbparameters.cpp:100
namespace f4m_1404bc790 {
struct Base { void* vtable; uint64_t id; uint64_t flags; uint16_t extra; uint8_t formType; };
struct BGSReverbParameters : Base { void* data; uint32_t first; uint32_t second; uint32_t third; uint8_t fourth; uint32_t fifth; };
extern void* DAT_142c91ba8;
extern void* DAT_142c91948;
void TESForm_ctor(Base*);
BGSReverbParameters* BGSReverbParameters_ctor(BGSReverbParameters* reverb) {
    TESForm_ctor(reverb);
    reverb->vtable = &DAT_142c91948;
    reverb->formType = 0x8a;
    reverb->data = &DAT_142c91ba8;
    reverb->first = 0x032004e2;
    reverb->second = 0x6464;
    reverb->third = 0x64000064;
    reverb->fourth = 0x64;
    reverb->fifth = 0;
    return reverb;
}
}   // namespace f4m_1404bc790

// @f4 0x1404bc800
// BGSReverbParameters::InitializeData   bgsreverbparameters.cpp:112
namespace f4m_1404bc810 {
// Sets a reverb parameters form's data to its defaults.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
struct ReverbParams
{
    uint16_t decayTime;
    uint16_t hfReference;
    int8_t roomFilter;
    int8_t roomHFFilter;
    int8_t reflections;
    int8_t reverb;
    int8_t decayHFRatio;
    int8_t reflectionDelay;
    int8_t reverbDelay;
    int8_t diffusionPct;
    int8_t densityPct;
};

// src: RTTI (BGSReverbParameters)
class BGSReverbParameters
{
public:
    void BGSReverbParameters_InitializeData();

    unsigned char unknown000[0x28];
    ReverbParams data;
    unsigned char unknown036[0x2];
    uint32_t reverbClass;
};

void BGSReverbParameters::BGSReverbParameters_InitializeData()
{
    data.decayTime = 1250;
    data.hfReference = 800;
    data.roomFilter = 100;
    data.roomHFFilter = 100;
    data.reflections = 0;
    data.reverb = 0;
    data.decayHFRatio = 100;
    data.reflectionDelay = 0;
    data.reverbDelay = 0;
    data.diffusionPct = 100;
    data.densityPct = 100;
    reverbClass = 0;
}
}   // namespace f4m_1404bc810

// @f4 0x1404bc830
// BGSReverbParameters::Load   bgsreverbparameters.cpp:132
namespace f4m_1404bc840 {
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
    CHUNK_ANAM = 0x4D414E41,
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

struct ReverbData
{
    uint16_t m_decayTime;       // 28
    uint16_t m_hfReference;     // 2a
    uint8_t m_values[0xe - 0x4];
};

class BGSReverbParameters : public TESForm
{
public:
    bool Load(TESFile* file);

    uint8_t pad20[0x28 - 0x20];
    ReverbData m_data;          // 28
    uint8_t pad36[0x38 - 0x36];
    uint32_t m_reverbClass;     // 38
};

// src: RTTI (BGSReverbParameters vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSReverbParameters::Load(TESFile* file)
{
    bool result = false;
    if (file->TESFile_GetTESForm() == 0x8a) {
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
            case CHUNK_DATA:
                result = file->TESFile_GetChunkData(&m_data, sizeof(m_data));
                if (m_data.m_decayTime > 20000)
                    m_data.m_decayTime = 20000;
                else if (m_data.m_decayTime < 100)
                    m_data.m_decayTime = 100;
                if (m_data.m_hfReference > 20000)
                    m_data.m_hfReference = 20000;
                else if (m_data.m_hfReference < 20)
                    m_data.m_hfReference = 20;
                break;
            case CHUNK_ANAM:
                file->TESFile_GetChunkData(&m_reverbClass, sizeof(m_reverbClass));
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
    }
    return result;
}
}   // namespace f4m_1404bc840

// @f4 0x1404bcaa0
// BGSReverbParameters::InitItemImpl   bgsreverbparameters.cpp:173
namespace f4m_1404bcab0 {
struct Object1404bcab0 {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0x24];
    uint32_t counter;

    // Flag bit 3.
    bool HasFlag3() const { return (flags >> 3) & 1; }
};

extern uint32_t DAT_1436efde0;

void TESForm_SetInitialized(Object1404bcab0* object, bool value);

// Unless flag bit 3 is set, wraps the counter at the global limit and updates the object.
void BGSReverbParameters_InitItemImpl(Object1404bcab0* object)
{
    if (object->HasFlag3())
        return;
    if (object->counter >= DAT_1436efde0)
        object->counter = 0;
    TESForm_SetInitialized(object, true);
}
}   // namespace f4m_1404bcab0

// @f4 0x1404bcad0
// BGSReverbParameters::ReverbParams::operator==   bgsreverbparameters.cpp:84
namespace f4m_1404bcae0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
	unsigned short u2;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	unsigned char u7;
	unsigned char u8;
	unsigned char u9;
	char pad0a[0x1];
	unsigned char ub;
	unsigned char uc;
};

struct Object
{
	unsigned short u0;
	unsigned short u2;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	unsigned char u7;
	unsigned char u8;
	unsigned char u9;
	unsigned char ua;
	unsigned char ub;
	unsigned char uc;
};



unsigned char BGSReverbParameters_ReverbParams_op_equals(Object* apThis, Arg1* apArg1)
{
	if (apThis->u0 == (unsigned short)apArg1->u0)
	{
	if (apThis->u2 == (unsigned short)apArg1->u2)
	{
	if (apThis->u4 == (unsigned char)apArg1->u4)
	{
	if (apThis->u5 == (unsigned char)apArg1->u5)
	{
	if (apThis->u6 == (unsigned char)apArg1->u6)
	{
	unsigned char v0 = apArg1->u7;
	if (apThis->u7 == (unsigned char)v0)
	{
	if (apThis->u8 == (unsigned char)apArg1->u8)
	{
	if (apThis->u9 == (unsigned char)apArg1->u9)
	{
	if (apThis->ua == (signed char)((unsigned char)v0))
	{
	if (apThis->ub == (unsigned char)apArg1->ub)
	{
	unsigned char v1 = apArg1->uc;
	if (apThis->uc == (unsigned char)v1)
	{
	return 1;
	}
	}
	}
	}
	}
	}
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_1404bcae0

// @f4 0x1404bcb50
// BGSReverbParameters::QReverbClassCount   bgsreverbparameters.cpp:39
namespace f4m_1404bcb60 {
// mov eax, dword ptr [rip -> DAT_1436efde0]. // src: reasoned name

extern "C" { extern int DAT_1436efde0; }

int BGSReverbParameters_QReverbClassCount(void)
{
    return DAT_1436efde0;
}
}   // namespace f4m_1404bcb60

// @f4 0x1404bcb60
// BGSReverbParameters::DoGetRoomLevel   bgsreverbparameters.cpp:187
namespace f4m_1404bcb70 {
struct Record_1404bcb70
{
    unsigned __int64 unk00;
    unsigned int unk08;
    signed char value;
};

int BGSReverbParameters_DoGetRoomLevel(const Record_1404bcb70* record)
{
    return record->value * 100;
}
}   // namespace f4m_1404bcb70

// @f4 0x1404bcb70
// BGSReverbParameters::DoGetRoomHFLevel   bgsreverbparameters.cpp:188
namespace f4m_1404bcb80 {
struct Record_1404bcb80
{
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned char unk0c;
    signed char value;
};
int BGSReverbParameters_DoGetRoomHFLevel(const Record_1404bcb80* record)
{
    return record->value * 100;
}
}   // namespace f4m_1404bcb80

// @f4 0x1404bcb80
// BGSReverbParameters::DoGetDecayTime   bgsreverbparameters.cpp:189
namespace f4m_1404bcb90 {
// The decay time in seconds (stored in milliseconds).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetDecayTime() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 02; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetDecayTime() const
{
    return static_cast<float>(decayTime) * 0.001f;
}
}   // namespace f4m_1404bcb90

// @f4 0x1404bcba0
// BGSReverbParameters::DoGetDecayHFRatio   bgsreverbparameters.cpp:190
namespace f4m_1404bcbb0 {
// The decay high-frequency ratio (stored in hundredths).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetDecayHFRatio() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 03; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetDecayHFRatio() const
{
    return static_cast<float>(decayHFRatio) * 0.01f;
}
}   // namespace f4m_1404bcbb0

// @f4 0x1404bcbc0
// BGSReverbParameters::DoGetReflectionLevel   bgsreverbparameters.cpp:191
namespace f4m_1404bcbd0 {
struct Record_1404bcbd0
{
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned short unk0c;
    signed char value;
};
int BGSReverbParameters_DoGetReflectionLevel(const Record_1404bcbd0* record)
{
    return record->value * 100;
}
}   // namespace f4m_1404bcbd0

// @f4 0x1404bcbd0
// BGSReverbParameters::DoGetReflectionDelay   bgsreverbparameters.cpp:192
namespace f4m_1404bcbe0 {
// The reflection delay in seconds (stored in steps of 1.2 milliseconds).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetReflectionDelay() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 05; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetReflectionDelay() const
{
    return static_cast<float>(reflectionDelay) * 0.0012f;
}
}   // namespace f4m_1404bcbe0

// @f4 0x1404bcbf0
// BGSReverbParameters::DoGetReverbLevel   bgsreverbparameters.cpp:193
namespace f4m_1404bcc00 {
struct Record_1404bcc00
{
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned short unk0c;
    unsigned char unk0e;
    signed char value;
};
int BGSReverbParameters_DoGetReverbLevel(const Record_1404bcc00* record)
{
    return record->value * 100;
}
}   // namespace f4m_1404bcc00

// @f4 0x1404bcc00
// BGSReverbParameters::DoGetReverbDelay   bgsreverbparameters.cpp:194
namespace f4m_1404bcc10 {
// The reverb delay in seconds (stored in milliseconds).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetReverbDelay() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 07; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetReverbDelay() const
{
    return static_cast<float>(reverbDelay) * 0.001f;
}
}   // namespace f4m_1404bcc10

// @f4 0x1404bcc20
// BGSReverbParameters::DoGetDiffusion   bgsreverbparameters.cpp:195
namespace f4m_1404bcc30 {
// The diffusion, as stored.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetDiffusion() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 08; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetDiffusion() const
{
    return static_cast<float>(diffusion);
}
}   // namespace f4m_1404bcc30

// @f4 0x1404bcc40
// BGSReverbParameters::DoGetDensity   bgsreverbparameters.cpp:196
namespace f4m_1404bcc50 {
// The density, as stored.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetDensity() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 09; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetDensity() const
{
    return static_cast<float>(density);
}
}   // namespace f4m_1404bcc50

// @f4 0x1404bcc60
// BGSReverbParameters::DoGetHFReference   bgsreverbparameters.cpp:197
namespace f4m_1404bcc70 {
// The high-frequency reference, as stored.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-0A)
class BSIReverbType
{
public:
    virtual int32_t DoGetRoomLevel() const = 0;
    virtual int32_t DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int32_t DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int32_t DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
};

// src: RTTI (BGSReverbParameters; BSIReverbType at +0x20); the fields are named after the getters that read them.
class BGSReverbParameters : public TESForm, public BSIReverbType
{
public:
    float DoGetHFReference() const;   // src: CommonLibF4 FormComponents.h (BSIReverbType slot 0A; vtable from the f4decomp symbol map)

    uint16_t decayTime;         // 028
    uint16_t hfReference;       // 02A
    unsigned char unknown02C[0x4];
    uint8_t decayHFRatio;       // 030
    uint8_t reflectionDelay;    // 031
    uint8_t reverbDelay;        // 032
    uint8_t diffusion;          // 033
    uint8_t density;            // 034
};

float BGSReverbParameters::DoGetHFReference() const
{
    return static_cast<float>(hfReference);
}
}   // namespace f4m_1404bcc70

// @f4 0x1404bcc70
// TESFile::GetChunkDataStruct<BGSReverbParameters::ReverbParams>   tesfile.h:628
namespace f4m_1404bcc80 {
void TESFile_GetChunkData(void*, void*, int);

void TESFile_GetChunkDataStruct(void* apArg1, void* apArg2)
{
    TESFile_GetChunkData(apArg1, apArg2, 0xe);
}
}   // namespace f4m_1404bcc80

// @f4 0x1404bcc80
// ConcreteFormFactory<BGSReverbParameters,138>::ConcreteFormFactory<BGSReverbParameters,138>   tesform.h:206
namespace f4m_1404bcc90 {
class TESForm;
class BGSReverbParameters;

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
ConcreteFormFactory<BGSReverbParameters, 138>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(138, this);
}
}   // namespace f4m_1404bcc90

// @f4 0x1404bcd00
// ConcreteFormFactory<BGSReverbParameters,138>::~ConcreteFormFactory<BGSReverbParameters,138>   tesform.h:207
namespace f4m_1404bcd10 {
class TESForm;
class BGSReverbParameters;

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
ConcreteFormFactory<BGSReverbParameters, 138>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(138);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404bcd10

// @f4 0x1404bcd60
// ConcreteFormFactory<BGSReverbParameters,138>::`scalar deleting destructor'
namespace f4m_1404bcd70 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSReverbParameters (form type 0x8a).
struct BGSReverbParametersFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c91c08; // ConcreteFormFactory<BGSReverbParameters, 138> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSReverbParametersFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSReverbParameters,138> (scalar deleting destructor)
BGSReverbParametersFormFactory* BGSReverbParametersFormFactory_DeletingDestructor(BGSReverbParametersFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c91c08;
    IFormFactory_UnregisterFormFactory(0x8a);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1404bcd70

// @f4 0x1404bcdd0
// ConcreteObjectFormFactory<BGSReverbParameters,138,102,8>::`scalar deleting destructor'
namespace f4m_1404bcde0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c91c08[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSReverbParameters; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSReverbParameters(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c91c08;
    IFormFactory_UnregisterFormFactory(138);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404bcde0

// @f4 0x1404bce40
// BGSReverbParameters::`scalar deleting destructor'
namespace f4m_1404bce50 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BGSReverbParameters (src: RTTI)
struct BGSReverbParameters {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableBSIReverbType;
};

// src: RTTI vtable ??_7BGSReverbParameters@@6B@
extern const void* const DAT_142c91948[];
// src: RTTI vtable ??_7BGSReverbParameters@@6BBSIReverbType@@@
extern const void* const DAT_142c91ba8[];
void TESForm_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BGSReverbParameters vtable)
BGSReverbParameters* BGSReverbParameters_ScalarDeletingDestructor(BGSReverbParameters* object, uint32_t flags)
{
    object->vtable = DAT_142c91948;
    object->vtableBSIReverbType = DAT_142c91ba8;
    TESForm_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404bce50

// @f4 0x1404bceb0
// ConcreteFormFactory<BGSReverbParameters,138>::Create   tesform.h:210
namespace f4m_1404bcec0 {
// MemoryManager globals (src: PDB 1.10.155)
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Vtables (src: PDB 1.10.155)
extern char DAT_142c91948;
extern char DAT_142c91ba8;

// Callees (src: PDB 1.10.155)
extern void MemoryManager_UpdateInitState(void* apBuffer, int* apInitFence);
extern void* MemoryManager_Allocate(void* apBuffer, unsigned int auiSize, unsigned int auiAlignment, bool abZeroed);
extern void TESForm_ctor(void* apForm);

// src: PDB 1.10.155 - BGSReverbParameters layout (0x40 bytes total)
struct BGSReverbParameters
{
    void* __vftable;              // 0x00
    void* pad_08;                 // 0x08
    unsigned int pad_10;          // 0x10
    unsigned int pad_14;          // 0x14
    unsigned short pad_18;        // 0x18
    unsigned char pad_1a;         // 0x1a (cFormType)
    unsigned char pad_1b;         // 0x1b
    char pad_1c;                  // 0x1c
    char pad_1d;                  // 0x1d
    char pad_1e;                  // 0x1e
    char pad_1f;                  // 0x1f
    void* vftable_20;             // 0x20 (BSIReverbType vtable)
    unsigned int Data_28;         // 0x28
    unsigned int Data_2c;         // 0x2c
    unsigned int Data_30;         // 0x30
    unsigned char Data_34;        // 0x34
    char pad_35;                  // 0x35
    char pad_36;                  // 0x36
    char pad_37;                  // 0x37
    unsigned int uiReverbClass;   // 0x38
    char pad_3c[8];               // 0x3c
};

// src: PDB 1.10.155 - ConcreteFormFactory<BGSReverbParameters,138>::Create
BGSReverbParameters* ConcreteFormFactory_Create(void* apFactory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    BGSReverbParameters* pForm = (BGSReverbParameters*)MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, false);
    if (pForm)
    {
        TESForm_ctor(pForm);
        pForm->pad_1a = 0x8a;
        pForm->__vftable = &DAT_142c91948;
        pForm->Data_28 = 0x32004e2;
        pForm->vftable_20 = &DAT_142c91ba8;
        pForm->Data_2c = 0x6464;
        pForm->Data_30 = 0x64000064;
        pForm->Data_34 = 0x64;
        pForm->uiReverbClass = 0;
        return pForm;
    }
    return pForm;
}
}   // namespace f4m_1404bcec0

// @f4 0x1404bcf40
// ConcreteFormFactory<BGSReverbParameters,138>::GetFormID   tesform.h:219
namespace f4m_1404bcf50 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSReverbParameters factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSReverbParametersFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8a);
}
}   // namespace f4m_1404bcf50

// @f4 0x1404bcf50
// ConcreteFormFactory<BGSReverbParameters,138>::GetFormName   tesform.h:215
namespace f4m_1404bcf60 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bcf60

// @f4 0x1404bcf60
// ConcreteObjectFormFactory<BGSReverbParameters,138,102,8>::GetObjectCategory   tesform.h:235
namespace f4m_1404bcf70 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSReverbParameters factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSReverbParametersFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1404bcf70

// @f4 0x1404bcf70
// ConcreteObjectFormFactory<BGSReverbParameters,138,102,8>::GetObjectName   tesform.h:233
namespace f4m_1404bcf80 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404bcf80

// @f4 0x1404bcf80
// ConcreteObjectFormFactory<BGSReverbParameters,138,102,8>::GetObjectType   tesform.h:234
namespace f4m_1404bcf90 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSReverbParameters factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSReverbParametersFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x66);
}
}   // namespace f4m_1404bcf90

// @f4 0x1429d0680
// `anonymous namespace'::`dynamic initializer for 'sReverbClassNames''   bgsreverbparameters.cpp:28
namespace f4m_1429d0690 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436efdf0[];
void SettingT_InitCollection();
void destroy_sReverbClassNames();
int atexit_f(void (*callback)());

// src: string sReverbClassNames; registers the game setting and its exit handler.
int RegisterSReverbClassNames() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436efdf0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sReverbClassNames);
}
}   // namespace f4m_1429d0690

// @f4 0x1429d06e0
// `anonymous namespace'::`dynamic initializer for 'sReverbFactory''   bgsreverbparameters.cpp:25
namespace f4m_1429d06f0 {
extern void* DAT_1436efdc8;
extern void* DAT_142c91c58[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sReverbFactory();
int atexit_f(void (*apFunc)());

void init_sReverbFactory()
{
	IFormFactory_RegisterFormFactory(0x8a, &DAT_1436efdc8);
	DAT_1436efdc8 = DAT_142c91c58;
	atexit_f(destroy_sReverbFactory);
}
}   // namespace f4m_1429d06f0

// @f4 0x1429d0710
// `anonymous namespace'::`dynamic initializer for 'uiReverbClassCount''   bgsreverbparameters.cpp:27
namespace f4m_1429d0720 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436efdd8[];
void SettingT_InitCollection();
void destroy_uiReverbClassCount();
int atexit_f(void (*callback)());

// src: string uiReverbClassCount; registers the game setting and its exit handler.
int RegisteruiReverbClassCount() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436efdd8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uiReverbClassCount);
}
}   // namespace f4m_1429d0720

// @f4 0x142b6be70
// `anonymous namespace'::`dynamic atexit destructor for 'sReverbClassNames''
namespace f4m_142b6be80 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436efdf0;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void destroy_sReverbClassNames()
{
    DAT_1436efdf0.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436efdf0);
    Setting_dtor(&DAT_1436efdf0);
}
}   // namespace f4m_142b6be80

// @f4 0x142b6bee0
// `anonymous namespace'::`dynamic atexit destructor for 'uiReverbClassCount''
namespace f4m_142b6bef0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "uiReverbClassCount" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436efdd8;

void SettingDestructor_uiReverbClassCount()
{
    DAT_1436efdd8 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1436efdd8);

    Setting_dtor(&DAT_1436efdd8);
}
}   // namespace f4m_142b6bef0
