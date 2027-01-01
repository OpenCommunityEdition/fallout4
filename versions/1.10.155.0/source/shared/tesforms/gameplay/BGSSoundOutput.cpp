#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include <string.h>
#include <utility>
#include <stdlib.h>

// @f4 0x1404bfb80
// BGSSoundOutput::BGSSoundOutput   bgssoundoutput.cpp:74
namespace f4m_1404bfb90 {
// BGSSoundOutput's constructor: builds the TESForm base, installs both vtables, sets the form type
// (0x87) and clears the output model's attenuation and channel state.
// src: RTTI (??_7BGSSoundOutput@@6B@)

class TESForm;

void TESForm_ctor(TESForm* form);   // TESForm's constructor

class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();

    void* sourceFiles;    // +0x08
    uint32_t formFlags;   // +0x10
    uint32_t formID;      // +0x14
    uint16_t inGameFlags; // +0x18
    uint8_t formType;     // +0x1a
    uint8_t unk1b;
    uint32_t unk1c;
};

class __declspec(novtable) BSISoundOutputModel {
public:
    virtual ~BSISoundOutputModel();
};

class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
public:
    BGSSoundOutput();
    virtual ~BGSSoundOutput();

    void* attenuation;    // +0x28
    void* outputValues;   // +0x30
    void* staticAttenuation; // +0x38
    void* channels;       // +0x40
    uint16_t flags;       // +0x48
};

BGSSoundOutput::BGSSoundOutput()
    : attenuation(0), outputValues(0), staticAttenuation(0), channels(0), flags(0)
{
    formType = 0x87;
}
}   // namespace f4m_1404bfb90

// @f4 0x1404bfbd0
// BGSSoundOutput::~BGSSoundOutput   bgssoundoutput.cpp:80
namespace f4m_1404bfbe0 {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
};
extern void* DAT_142c92618[];
extern void* DAT_142c92878[];
void BGSSoundOutput_ClearData(Object* apThis);
void BSISoundOutputModel_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

void BGSSoundOutput_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c92618;
	apThis->pVtable20 = DAT_142c92878;
	BGSSoundOutput_ClearData(apThis);
	BSISoundOutputModel_dtor(&apThis->pVtable20);
	TESForm_dtor(apThis);
}
}   // namespace f4m_1404bfbe0

// @f4 0x1404bfc20
// BGSSoundOutput::Load   bgssoundoutput.cpp:196
namespace f4m_1404bfc30 {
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
    CHUNK_NAM1 = 0x314D414E,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_VNAM = 0x4D414E56,
    CHUNK_ENAM = 0x4D414E45,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_ATTN = 0x4E545441,
    CHUNK_ONAM = 0x4D414E4F,
    CHUNK_SNAM = 0x4D414E53,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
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

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void* AllocateDefaultAlignedBytes(size_t size);

// src: symbol map (BSISoundOutputModel)
class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();
};

class BGSAudioEffectChain;

// src: RTTI (BGSSoundOutput)
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
public:
    // src: reasoned name (ATTN chunk layout)
    struct AttenuationData
    {
        void SetupDoubleFade(float minDistance, float maxDistance, uint8_t curve0, uint8_t curve2);   // builds the curve

        void Set(float minDistance, float maxDistance, uint8_t curve0, uint8_t curve1, uint8_t curve2, uint8_t curve3)
        {
            m_fadeInStart = 0.0f;
            m_fadeInEnd = 0.0f;
            m_fadeOutStart = minDistance;
            m_fadeOutEnd = maxDistance;
            m_fadeInCurve[0] = 0;
            m_fadeInCurve[1] = 0;
            m_fadeInCurve[2] = 0;
            m_fadeInCurve[3] = 0;
            m_fadeOutCurve[0] = curve0;
            m_fadeOutCurve[1] = curve1;
            m_fadeOutCurve[2] = curve2;
            m_fadeOutCurve[3] = curve3;
        }

        float m_fadeInStart;        // 00
        float m_fadeInEnd;          // 04
        float m_fadeOutStart;       // 08
        float m_fadeOutEnd;         // 0c
        uint8_t m_fadeInCurve[4];   // 10
        uint8_t m_fadeOutCurve[4];  // 14
    };

    // src: symbol map (BGSSoundOutput::DynamicAttenuationCharacteristics)
    struct DynamicAttenuationCharacteristics
    {
        virtual ~DynamicAttenuationCharacteristics();
        DynamicAttenuationCharacteristics* BGSSoundOutput_DynamicAttenuationCharacteristics_ctor();       // constructor

        AttenuationData m_data; // 08
    };

    // src: symbol map (BGSSoundOutput::SpeakerArrays)
    struct SpeakerArrays
    {
        SpeakerArrays* BGSSoundOutput_SpeakerArrays_ctor();                           // constructor

        uint8_t m_data[0x18];
    };

    // src: reasoned name (old ANAM chunk layout)
    struct OldAttenuationData
    {
        uint32_t m_unknown00;   // 00
        float m_minDistance;    // 04
        float m_maxDistance;    // 08
        uint8_t m_curveSet;     // 0c
        uint8_t m_curve[4];     // 0d
    };

    // src: reasoned name (FNAM/NAM1 data)
    struct Data
    {
        uint32_t m_value;
    };

    virtual bool Load(TESFile* file);

    DynamicAttenuationCharacteristics* m_attenuation;   // 28 ANAM/ATTN
    SpeakerArrays* m_speakerArrays;                     // 30 ONAM
    BGSAudioEffectChain* m_effectChain;                 // 38 ENAM
    Data m_data;                                        // 40 FNAM/NAM1
    uint32_t m_type;                                    // 44 MNAM
    uint16_t m_staticAttenuation;                       // 48 VNAM
};

// src: symbol map (BGSSoundOutput::Load)
bool BGSSoundOutput::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0x87)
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
            file->TESFile_GetChunkData_2(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_NAM1:
            file->TESFile_GetChunkData_2(&m_data, sizeof(m_data));
            break;
        case CHUNK_FNAM:
            file->TESFile_GetChunkData_2(&m_data, sizeof(m_data));
            m_data.m_value &= 0x00ffffff;
            m_data.m_value |= 0x32000000;
            break;
        case CHUNK_MNAM: {
            uint32_t type = 0;
            file->TESFile_GetChunkData_2(&type, sizeof(type));
            m_type = type;
            break;
        }
        case CHUNK_VNAM:
            file->TESFile_GetChunkData_2(&m_staticAttenuation, sizeof(m_staticAttenuation));
            break;
        case CHUNK_ENAM: {
            uint32_t formID = 0;
            if (file->TESFile_GetChunkData_2(&formID, sizeof(formID)))
                m_effectChain = (BGSAudioEffectChain*)(uintptr_t)formID;
            break;
        }
        case CHUNK_ANAM: {
            if (!m_attenuation) {
                void* memory = AllocateDefaultAlignedBytes(sizeof(DynamicAttenuationCharacteristics));
                m_attenuation = memory ? static_cast<DynamicAttenuationCharacteristics*>(memory)->BGSSoundOutput_DynamicAttenuationCharacteristics_ctor() : 0;
            }
            OldAttenuationData old;
            file->TESFile_GetChunkData_2(&old, sizeof(old));
            DynamicAttenuationCharacteristics* attenuation = m_attenuation;
            if (!old.m_curveSet)
                attenuation->m_data.SetupDoubleFade(old.m_minDistance, old.m_maxDistance, old.m_curve[0], old.m_curve[2]);
            else
                attenuation->m_data.Set(old.m_minDistance, old.m_maxDistance, old.m_curve[0], old.m_curve[1], old.m_curve[2],
                                        old.m_curve[3]);
            break;
        }
        case CHUNK_ATTN:
            if (!m_attenuation) {
                void* memory = GetMemoryManager().Allocate(sizeof(DynamicAttenuationCharacteristics), 0, false);
                m_attenuation = memory ? static_cast<DynamicAttenuationCharacteristics*>(memory)->BGSSoundOutput_DynamicAttenuationCharacteristics_ctor() : 0;
            }
            file->TESFile_GetChunkData_2(&m_attenuation->m_data, sizeof(m_attenuation->m_data));
            break;
        case CHUNK_ONAM: {
            void* memory = GetMemoryManager().Allocate(sizeof(SpeakerArrays), 0, false);
            m_speakerArrays = memory ? static_cast<SpeakerArrays*>(memory)->BGSSoundOutput_SpeakerArrays_ctor() : 0;
            file->TESFile_GetChunkData_2(m_speakerArrays, sizeof(SpeakerArrays));
            break;
        }
        case CHUNK_SNAM: {
            uint32_t formID = 0;    // obsolete chunk, no longer read
            break;
        }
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
}   // namespace f4m_1404bfc30

// @f4 0x1404c00a0
// BGSSoundOutput::InitItemImpl   bgssoundoutput.cpp:281
namespace f4m_1404c00b0 {
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
};

class BGSAudioEffectChain : public TESForm
{
};

struct FormLoadContext;

class BGSSoundOutput : public TESForm
{
public:
    uint64_t outputSettings;
    uint64_t attenuationSettings;
    uint64_t reverbSettings;

    union
    {
        uint32_t effectChainId;
        BGSAudioEffectChain* effectChain;
    };

    void BGSSoundOutput_InitItemImpl();
};

FormLoadContext* TESForm_GetFile(TESForm* form, int32_t fileIndex);
void TESForm_AddCompileIndex(uint32_t* formId, FormLoadContext* loadContext);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);

void BGSSoundOutput::BGSSoundOutput_InitItemImpl()
{
    uint32_t id = effectChainId;
    if (id)
    {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(this, -1));
        effectChain = dynamic_cast<BGSAudioEffectChain*>(TESForm_GetFormByNumericID(id));
    }
}
}   // namespace f4m_1404c00b0

// @f4 0x1404c0110
// BGSSoundOutput::ClearData   bgssoundoutput.cpp:289
namespace f4m_1404c0120 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BGSSoundOutput_ClearData(int64_t argument1)

{
  uint64_t *value1;
  uint64_t value2;
  
  *(uint64_t *)(argument1 + 0x40) = 0;
  *(uint16_t *)(argument1 + 0x48) = 0;
  value1 = *(uint64_t **)(argument1 + 0x28);
  if (value1 != (uint64_t *)0x0) {
    (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  value2 = *(uint64_t *)(argument1 + 0x30);
  *(uint64_t *)(argument1 + 0x28) = 0;
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value2),(uint64_t)(0));
  *(uint64_t *)(argument1 + 0x30) = 0;
  *(uint64_t *)(argument1 + 0x38) = 0;
  return;
}
}   // namespace f4m_1404c0120

// @f4 0x1404c01a0
// BGSSoundOutput::DynamicAttenuationCharacteristics::DynamicAttenuationCharacteristics   bgssoundoutput.cpp:57
namespace f4m_1404c01b0 {
// BGSSoundOutput_DynamicAttenuationCharacteristics_ctor: 100 bytes.
// BGSSoundOutput::DynamicAttenuationCharacteristics constructor
// src: PDB 1.10.155

// Vtable for DynamicAttenuationCharacteristics
// extern "C" const void* const DAT_142c925f0[];
extern "C" const unsigned char DAT_142c925f0[];

// ucDefaultFadeInAS - 4 byte array
extern "C" const unsigned char BGSSoundOutput_DynamicAttenuationCharacteristics_ucDefaultFadeInAS[4];

// ucDefaultFadeOutAS - 4 byte array
extern "C" const unsigned char BGSSoundOutput_DynamicAttenuationCharacteristics_ucDefaultFadeOutAS[4];

// memcpy_s IAT entry
extern "C" void* const imp_memcpy_s;

struct DataType {
    float fFadeInStart;
    float fFadeInEnd;
    float fFadeOutStart;
    float fFadeOutEnd;
    unsigned char ucFadeInCurveA[4];
    unsigned char ucFadeOutCurveA[4];
};

struct DynamicAttenuationCharacteristics {
    void* vftable;
    DataType Data;
};

DynamicAttenuationCharacteristics* BGSSoundOutput_DynamicAttenuationCharacteristics_ctor(DynamicAttenuationCharacteristics* self)
{
    // Set vtable pointer: lea rax, [rip -> DAT_142c925f0]; mov [rcx], rax
    self->vftable = (void*)DAT_142c925f0;

    // mov r9d, 4; mov rbx, rcx
    // Set fFadeOutStart = 700.0f (0x442f0000)
    self->Data.fFadeOutStart = 700.0f;

    // Set fFadeOutEnd = 4000.0f (0x457a0000)
    self->Data.fFadeOutEnd = 4000.0f;

    // xor eax, eax; mov qword ptr [rcx + 8], rax
    // Zero fFadeInStart and fFadeInEnd (QWORD at &Data.fFadeInStart)
    self->Data.fFadeInStart = 0.0f;
    self->Data.fFadeInEnd = 0.0f;

    // lea r8, [rip -> BGSSoundOutput_DynamicAttenuationCharacteristics_ucDefaultFadeInAS]; add rcx, 0x18; mov edx, r9d; call memcpy_s
    // Copy ucDefaultFadeInAS to ucFadeInCurveA (4 bytes)
    memcpy_s(self->Data.ucFadeInCurveA, 4, BGSSoundOutput_DynamicAttenuationCharacteristics_ucDefaultFadeInAS, 4);

    // mov r9d, 4; lea rcx, [rbx + 0x1c]; lea r8, [rip -> BGSSoundOutput_DynamicAttenuationCharacteristics_ucDefaultFadeOutAS]; mov edx, r9d; call memcpy_s
    // Copy ucDefaultFadeOutAS to ucFadeOutCurveA (4 bytes)
    memcpy_s(self->Data.ucFadeOutCurveA, 4, BGSSoundOutput_DynamicAttenuationCharacteristics_ucDefaultFadeOutAS, 4);

    return self;
}
}   // namespace f4m_1404c01b0

// @f4 0x1404c0210
// BGSSoundOutput::DynamicAttenuationCharacteristics::GetMaxDistance   bgssoundoutput.cpp:306
namespace f4m_1404c0220 {
extern float fAbsoluteMaxDistC_f;

float BGSSoundOutput_DynamicAttenuationCharacteristics_GetMaxDistance(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1f);
    if (!(value1 != 0)) {
        const float value2 = *reinterpret_cast<const float*>(arg1 + 0x14);
        return value2;
    }
    const float value2 = fAbsoluteMaxDistC_f;
    return value2;
}
}   // namespace f4m_1404c0220

// @f4 0x1404c0820
// BGSSoundOutput::DoGetUsesHRTF   bgssoundoutput.cpp:425
namespace f4m_1404c0830 {
// BGSSoundOutput_DoGetUsesHRTF: whether the 32-bit value at +0x24 is zero.
// src: reasoned (name unknown)
struct Object_1404c0830 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t unk20;  // 20
    uint32_t value;  // 24

    bool BGSSoundOutput_DoGetUsesHRTF();
};

bool Object_1404c0830::BGSSoundOutput_DoGetUsesHRTF()
{
    return value == 0;
}
}   // namespace f4m_1404c0830

// @f4 0x1404c0830
// BGSSoundOutput::DoGetHasSpeakerBias   bgssoundoutput.cpp:428
namespace f4m_1404c0840 {
struct Record_1404c0840
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int unk20;
    unsigned int value;
};

bool BGSSoundOutput_DoGetHasSpeakerBias(const Record_1404c0840* record)
{
    return record->value == 1;
}
}   // namespace f4m_1404c0840

// @f4 0x1404c0840
// BGSSoundOutput::DoGetSupportedInputChannels   bgssoundoutput.cpp:431
namespace f4m_1404c0850 {
class BGSSoundOutput;

unsigned int BGSSoundOutput_DoGetSupportedInputChannels(const BGSSoundOutput*)
{
    return 0x2u;
}
}   // namespace f4m_1404c0850

// @f4 0x1404c0850
// BGSSoundOutput::DoGetAttenuatesWithDistance   bgssoundoutput.cpp:434
namespace f4m_1404c0860 {
struct Record_1404c0860
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
};
unsigned int BGSSoundOutput_DoGetAttenuatesWithDistance(const Record_1404c0860* record)
{
    return record->unk20 & 0x1u;
}
}   // namespace f4m_1404c0860

// @f4 0x1404c0860
// BGSSoundOutput::DoGetUseDoppler   bgssoundoutput.cpp:437
namespace f4m_1404c0870 {
struct Flags
{
	char pad00[0x20];
	unsigned int uiFlags;
};

unsigned int BGSSoundOutput_DoGetUseDoppler(const Flags* apThis)
{
	return (apThis->uiFlags >> 2) & 0x1;
}
}   // namespace f4m_1404c0870

// @f4 0x1404c0870
// BGSSoundOutput::DoGetUseSoSDelay   bgssoundoutput.cpp:440
namespace f4m_1404c0880 {
struct Flags
{
	char pad00[0x20];
	unsigned int uiFlags;
};

unsigned int BGSSoundOutput_DoGetUseSoSDelay(const Flags* apThis)
{
	return (apThis->uiFlags >> 3) & 0x1;
}
}   // namespace f4m_1404c0880

// @f4 0x1404c0880
// BGSSoundOutput::DoGetAttenuation   bgssoundoutput.cpp:444
namespace f4m_1404c0890 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSSoundOutput_DoGetAttenuation(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404c0890

// @f4 0x1404c0890
// BGSSoundOutput::DoGetSpeakerBias   bgssoundoutput.cpp:496
namespace f4m_1404c08a0 {
struct AttenuationCharacteristics;

struct SpeakerBias
{
    uint8_t percentages[8];
};

struct SoundOutputModel
{
    void* vtable;
    AttenuationCharacteristics* attenuation;
    const SpeakerBias* speakerBias;

    bool BGSSoundOutput_DoGetSpeakerBias(uint32_t sourceChannels, uint32_t channel, float (&levels)[8]) const;
};

bool SoundOutputModel::BGSSoundOutput_DoGetSpeakerBias(uint32_t sourceChannels, uint32_t channel, float (&levels)[8]) const
{
    const SpeakerBias* bias = speakerBias;
    if (bias && sourceChannels <= 2)
    {
        int32_t biasIndex = 0;
        if (sourceChannels == 2)
            biasIndex = static_cast<int32_t>(channel + 1);
        const float percentToLevel = 0.01f;
        for (size_t speaker = 0; speaker < 8; ++speaker)
            levels[speaker] = bias[biasIndex].percentages[speaker] * percentToLevel;
        return true;
    }
    const float muted[8] = {};
    memcpy(levels, muted, sizeof(levels));
    return false;
}
}   // namespace f4m_1404c08a0

// @f4 0x1404c0990
// BGSSoundOutput::DoGetAudibility   bgssoundoutput.cpp:451
namespace f4m_1404c09a0 {
// Whether a sound is audible at a distance: always without distance attenuation or attenuation data, otherwise when the attenuation at that distance is above 0.00001.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: CommonLibF4 FormComponents.h (slots 00-09)
class BSISoundOutputModel
{
public:
    // CommonLibF4 names the type only; its slots by their vtable offset
    struct BSIAttenuationCharacteristics
    {
        virtual ~BSIAttenuationCharacteristics();
        virtual void unknownVirtual008() const;
        virtual void unknown010() const;
        virtual float unknown018(float distance) const;
    };

    virtual ~BSISoundOutputModel();
    virtual bool DoGetUsesHRTF() const = 0;
    virtual bool DoGetHasSpeakerBias() const = 0;
    virtual bool DoGetSpeakerBias(uint32_t srcChannels, uint32_t channel, float (&levels)[8]) const = 0;
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool DoGetUseDoppler() const = 0;
    virtual bool DoGetUseSoSDelay() const = 0;
    virtual bool DoGetAudibility(float distance) const = 0;
    virtual uint32_t DoGetSupportedInputChannels() const = 0;
    virtual const BSIAttenuationCharacteristics* DoGetAttenuation() const = 0;
};

// src: RTTI (BGSSoundOutput; BSISoundOutputModel at +0x20)
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
public:
    bool DoGetAudibility(float distance) const;   // src: CommonLibF4 FormComponents.h (BSISoundOutputModel slot 07; vtable from the f4decomp symbol map)
};

bool BGSSoundOutput::DoGetAudibility(float distance) const
{
    if (DoGetAttenuatesWithDistance())
    {
        const BSIAttenuationCharacteristics* attenuation = DoGetAttenuation();
        if (attenuation)
        {
            if (!(attenuation->unknown018(distance) > 0.00001f))
                return false;
            return true;
        }
    }
    return true;
}
}   // namespace f4m_1404c09a0

// @f4 0x1404c09f0
// BGSSoundOutput::DoGetReverbSendLevel   bgssoundoutput.cpp:463
namespace f4m_1404c0a00 {
// The reverb send level: the stored percentage as a fraction.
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
class BSISoundOutputModel
{
public:
    struct BSIAttenuationCharacteristics;

    virtual ~BSISoundOutputModel();
    virtual bool DoGetUsesHRTF() const = 0;
    virtual bool DoGetHasSpeakerBias() const = 0;
    virtual bool DoGetSpeakerBias(uint32_t srcChannels, uint32_t channel, float (&levels)[8]) const = 0;
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool DoGetUseDoppler() const = 0;
    virtual bool DoGetUseSoSDelay() const = 0;
    virtual bool DoGetAudibility(float distance) const = 0;
    virtual uint32_t DoGetSupportedInputChannels() const = 0;
    virtual const BSIAttenuationCharacteristics* DoGetAttenuation() const = 0;
    virtual float DoGetReverbSendLevel() const = 0;
};

// src: RTTI (BGSSoundOutput; BSISoundOutputModel at +0x20); members after CommonLibF4 TESForms.h, the byte at +0x43
// (inside what CommonLibF4 calls flags) named after the getter that reads it.
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
public:
    float DoGetReverbSendLevel() const;   // src: CommonLibF4 FormComponents.h (BSISoundOutputModel slot 0A; vtable from the f4decomp symbol map)

    void* attenuation;            // 028
    void* speakerOutputArrays;    // 030
    void* effectChain;            // 038
    unsigned char unknown040[0x3];
    uint8_t reverbSendPercent;    // 043
};

float BGSSoundOutput::DoGetReverbSendLevel() const
{
    return static_cast<float>(reverbSendPercent) * 0.01f;
}
}   // namespace f4m_1404c0a00

// @f4 0x1404c0a10
// BGSSoundOutput::DoGetSupportsMonitor   bgssoundoutput.cpp:467
namespace f4m_1404c0a20 {
// Returns the first sound category id.  src: traced callee
extern "C" uint32_t BGSAudioMonitors_QSmallRumbleMonitor();

// Returns the second sound category id.  src: traced callee
extern "C" uint32_t BGSAudioMonitors_QBigRumbleMonitor();

// The sound output object.  src: RTTI (BGSSoundOutput)
struct BGSSoundOutput {
    uint8_t m_pad00[0x20];
    uint32_t m_uField20;   // +0x20
};

// Reports whether the value is valid for the output.  src: RTTI
// (BGSSoundOutput, virtual function slot 11)
bool BGSSoundOutput_DoGetSupportsMonitor(BGSSoundOutput* self, uint32_t uValue)
{
    uint32_t uFlags = self->m_uField20;
    uint8_t ucBit = (uint8_t)(uFlags >> 1) & 1;

    if (!ucBit) {
        if (uValue == BGSAudioMonitors_QBigRumbleMonitor() || uValue == BGSAudioMonitors_QSmallRumbleMonitor())
            return false;
    }

    return true;
}
}   // namespace f4m_1404c0a20

// @f4 0x1404c0a50
// BGSSoundOutput::DoGetStaticAttenuation   bgssoundoutput.cpp:488
namespace f4m_1404c0a60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
};

unsigned int BGSSoundOutput_DoGetStaticAttenuation(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1404c0a60

// @f4 0x1404c0a60
// BGSSoundOutput::DoGetEffectChain   bgssoundoutput.cpp:535
namespace f4m_1404c0a70 {
struct Data_1404c0a70
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned char member;
};
struct Record_1404c0a70
{
    unsigned __int64 field00, field08, field10;
    Data_1404c0a70* data;
};

// src: reasoned - returns an embedded member address when the data object exists.
void* GetOptionalDataMember(const Record_1404c0a70* record)
{
    if (record->data)
        return &record->data->member;
    return 0;
}
}   // namespace f4m_1404c0a70

// @f4 0x1404c0a80
// BGSSoundOutput::DoGetDebugID   bgssoundoutput.cpp:521
namespace f4m_1404c0a90 {
struct VirtualTable {
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    void* unk28;   
    void* unk30;   
    void* unk38;   
    void* unk40;   
    void* unk48;   
    void* unk50;   
    void* unk58;   
    void* unk60;   
    void* unk68;   
    void* unk70;   
    void* unk78;   
    void* unk80;   
    void* unk88;   
    void* unk90;   
    void* unk98;   
    void* unkA0;   
    void* unkA8;   
    void* unkB0;   
    void* unkB8;   
    void* unkC0;   
    void* unkC8;   
    void* unkD0;   
    void* unkD8;   
    void* unkE0;   
    void* unkE8;   
    void* unkF0;   
    void* unkF8;   
    void* unk100;  
    void* unk108;  
    void* unk110;  
    void* unk118;  
    void* unk120;  
    void* unk128;  
    void* unk130;  
    void* unk138;  
    void* unk140;  
    void* unk148;  
    void* unk150;  
    void* unk158;  
    void* unk160;  
    void* unk168;  
    void* unk170;  
    void* unk178;  
    void* unk180;  
    void* unk188;  
    void* unk190;  
    void* unk198;  
    void* unk1A0;  
    void* unk1A8;  
    void* unk1B0;  
    void* unk1B8;  
    void* unk1C0;  
    void* unk1C8;  
    void* unk1D0;  
};

struct VirtualObject {
    VirtualTable* vtable;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
};

void BGSSoundOutput_DoGetDebugID(VirtualObject* self)
{
    VirtualObject* base = reinterpret_cast<VirtualObject*>(reinterpret_cast<char*>(self) - 0x20);
    typedef void (*VirtualMethod)(VirtualObject*);
    reinterpret_cast<VirtualMethod>(base->vtable->unk1D0)(base);
}
}   // namespace f4m_1404c0a90

// @f4 0x1404c0aa0
// BGSSoundOutput::DoGetTryPlayThroughController   bgssoundoutput.cpp:528
namespace f4m_1404c0ab0 {
struct Record_1404c0ab0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char BGSSoundOutput_DoGetTryPlayThroughController(const Record_1404c0ab0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404c0ab0

// @f4 0x1404c0b50
// `anonymous namespace'::SetupFadeOutOnly   bgssoundoutput.cpp:113
namespace f4m_1404c0b60 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	float f8;
	float fc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};



void SetupFadeOutOnly_f(Object* apThis, float afArg1, float afArg2, unsigned char auiArg3, unsigned char auiArg4, unsigned char auiArg5, unsigned char auiArg6)
{
	apThis->f8 = afArg1;
	apThis->fc = afArg2;
	apThis->u0 = 0;
	apThis->u10 = 0;
	apThis->u15 = (unsigned char)((unsigned char)auiArg4);
	apThis->u14 = (unsigned char)auiArg3;
	apThis->u16 = (unsigned char)((unsigned char)auiArg5);
	apThis->u17 = (unsigned char)((unsigned char)auiArg6);
}
}   // namespace f4m_1404c0b60

// @f4 0x1404c0b80
// BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>::Add<float,float>   bstobjectarena.h:207
namespace f4m_1404c0b90 {
struct Point2
{
    float x;
    float y;
};

struct PointArray
{
    Point2* points;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct PointList
{
    uint8_t listHeader[0x28];
    PointArray vertices;
};

Point2* BSTObjectArena_Reserve(PointList* list);

uint32_t BSTObjectArena_Add(PointList* list, float x, float y)
{
    Point2* point = BSTObjectArena_Reserve(list);
    if (point)
    {
        point->x = x;
        point->y = y;
    }
    return list->vertices.count - 1;
}
}   // namespace f4m_1404c0b90

// @f4 0x1404c0bf0
// TESFile::GetChunkFormID<BGSAudioEffectChain>   tesfile.h:600
namespace f4m_1404c0c00 {
uint64_t TESFile_GetChunkData_2(uint64_t, uint64_t, uint32_t);

uint64_t TESFile_GetChunkFormID(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = TESFile_GetChunkData_2(arg1, reinterpret_cast<uintptr_t>(&outputValue1), 4);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint32_t value3 = outputValue1;
        *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(value3);
        return callResult1;
    }
    return callResult1;
}
}   // namespace f4m_1404c0c00

// @f4 0x1404c0c60
// TESForm::InitItemTT<BGSAudioEffectChain,TESForm::DefaultFormIDResolver<BGSAudioEffectChain> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSAudioEffectChain_DEFINED")
namespace f4m_1404c0c70 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSAudioEffectChain_DEFINED
#define F4_FORM_REFERENCE_BGSAudioEffectChain_DEFINED
class BGSAudioEffectChain : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSAudioEffectChain>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSAudioEffectChain*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1404c0c70
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSAudioEffectChain_DEFINED")

// @f4 0x1404c0ce0
// BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1404c0cf0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1404c0cf0

// @f4 0x1404c0d20
// ConcreteFormFactory<BGSSoundOutput,135>::ConcreteFormFactory<BGSSoundOutput,135>   tesform.h:206
namespace f4m_1404c0d30 {
class TESForm;
class BGSSoundOutput;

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
ConcreteFormFactory<BGSSoundOutput, 135>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(135, this);
}
}   // namespace f4m_1404c0d30

// @f4 0x1404c0e10
// BGSSoundOutput::SpeakerArrays::SpeakerArrays   bgssoundoutput.h:89
namespace f4m_1404c0e20 {
extern unsigned char BGSSoundOutput_SpeakerArrays_defaultA[];

uint64_t BGSSoundOutput_SpeakerArrays_ctor(uint64_t arg1)
{
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(arg1), static_cast<size_t>(0x18), reinterpret_cast<const void*>(reinterpret_cast<uintptr_t>(BGSSoundOutput_SpeakerArrays_defaultA)), static_cast<size_t>(0x18)));
    return arg1;
}
}   // namespace f4m_1404c0e20

// @f4 0x1404c0e40
// BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1404c0e50 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_1404c0e50

// @f4 0x1404c0f60
// ConcreteFormFactory<BGSSoundOutput,135>::~ConcreteFormFactory<BGSSoundOutput,135>   tesform.h:207
namespace f4m_1404c0f70 {
class TESForm;
class BGSSoundOutput;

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
ConcreteFormFactory<BGSSoundOutput, 135>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(135);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404c0f70

// @f4 0x1404c1030
// TESForm::DefaultFormIDResolver<BGSAudioEffectChain>::operator()   tesform.h:1147
namespace f4m_1404c1040 {
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436e0588[];
extern unsigned char DAT_1436cb140[];

uint64_t TESForm_DefaultFormIDResolver_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value1);
    const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436e0588), 0);
    return callResult2;
}
}   // namespace f4m_1404c1040

// @f4 0x1404c1070
// ConcreteFormFactory<BGSSoundOutput,135>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404c1080 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundOutput;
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

ConcreteFormFactory<BGSSoundOutput, 135>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSSoundOutput, 135>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundOutput, 135>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404c1080
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404c10e0
// ConcreteObjectFormFactory<BGSSoundOutput,135,98,8>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404c10f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSSoundOutput;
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

ConcreteFormFactory<BGSSoundOutput, 135>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSSoundOutput, 135>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSSoundOutput, 135>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404c10f0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404c1150
// BGSSoundOutput::`scalar deleting destructor'
namespace f4m_1404c1160 {
struct MemoryManager;
struct SoundModel;
struct BGSSoundOutput;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c92618[];
extern const void* const DAT_142c92878[];

void BGSSoundOutput_ClearData(BGSSoundOutput*);
void BSISoundOutputModel_dtor(SoundModel*);
void TESForm_dtor(BGSSoundOutput*);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
void MemoryManager_Deallocate(MemoryManager*, void* memory, bool aligned);

struct SoundModel {
    const void* const* dispatch;
};

struct BGSSoundOutput {
    const void* const* formDispatch;
    uint64_t formState[3];
    SoundModel model;

    BGSSoundOutput* BGSSoundOutput_scalar_deleting_destructor(uint32_t flags);
};

BGSSoundOutput* BGSSoundOutput::BGSSoundOutput_scalar_deleting_destructor(uint32_t flags)
{
    formDispatch = DAT_142c92618;
    model.dispatch = DAT_142c92878;
    BGSSoundOutput_ClearData(this);
    BSISoundOutputModel_dtor(&model);
    TESForm_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1404c1160

// @f4 0x1404c11e0
// BSISoundOutputModel::BSIAttenuationCharacteristics::`scalar deleting destructor'
namespace f4m_1404c11f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSISoundOutputModel_BSIAttenuationCharacteristics_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSISoundOutputModel_BSIAttenuationCharacteristics_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSISoundOutputModel_BSIAttenuationCharacteristics_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404c11f0

// @f4 0x1404c1240
// BSISoundOutputModel::`scalar deleting destructor'
namespace f4m_1404c1250 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSISoundOutputModel_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSISoundOutputModel_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSISoundOutputModel_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404c1250

// @f4 0x1404c12a0
// BGSSoundOutput::DynamicAttenuationCharacteristics::`scalar deleting destructor'
namespace f4m_1404c12b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSISoundOutputModel_BSIAttenuationCharacteristics_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSSoundOutput_DynamicAttenuationCharacteristics_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSISoundOutputModel_BSIAttenuationCharacteristics_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404c12b0

// @f4 0x1404c1300
// BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1404c1310 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1404c1310

// @f4 0x1404c1370
// BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1404c1380 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_1404c1380

// @f4 0x1404c14c0
// BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1404c14d0 {
struct QueueBlock
{
    uint8_t payload[0x100];
    QueueBlock* next;
};

struct BlockQueue;
struct QueueBlockPool;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    uint8_t* writePosition;
    uint8_t* readPosition;
    uint32_t count;

    void BSTObjectArena_ClearFront(bool releaseBlock);
};

void BlockQueue::BSTObjectArena_ClearFront(bool releaseBlock)
{
    readPosition += 8;
    QueueBlock*& front = head;
    QueueBlock* block = front;
    if (readPosition >= block->payload + sizeof(block->payload))
    {
        QueueBlock* next = block->next;
        if (block == tail)
        {
            tailLink = &front;
            writePosition = 0;
            readPosition = 0;
            tail = 0;
        }
        else
        {
            readPosition = reinterpret_cast<uint8_t*>(next);
        }

        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, block);
        }
        else
        {
            block->next = recycled;
            recycled = front;
        }
        front = next;
    }
    --count;
}
}   // namespace f4m_1404c14d0

// @f4 0x1404c1550
// `anonymous namespace'::OLD_ATTN_DATA::ConvertToNewData   bgssoundoutput.cpp:149
namespace f4m_1404c1560 {

struct DataType {
    float fFadeInStart;
    float fFadeInEnd;
    float fFadeOutStart;
    float fFadeOutEnd;
    uint8_t ucFadeInCurveA[4];
    uint8_t ucFadeOutCurveA[4];
};
struct DynamicAttenuationCharacteristics {
    uint8_t pad_0[8];
    DataType Data;
    uint8_t pad_20[8];
};
struct OLD_ATTN_DATA {
    uint8_t pad_0[4];
    float fMin;
    float fMax;
    uint8_t bNew;
    uint8_t a;
    uint8_t b;
    uint8_t c;
    uint8_t d;
};
extern void SetupDoubleFade(DataType*, float, float, uint8_t, uint8_t);

// src: PC_PDB_2019 0x1404c1560
void OLD_ATTN_DATA_ConvertToNewData(OLD_ATTN_DATA* self, DynamicAttenuationCharacteristics& arNewData)
{
    if (self->bNew == 0) {
        SetupDoubleFade(&arNewData.Data, self->fMin, self->fMax, self->a, self->c);
        return;
    }

    uint8_t value10 = self->d;
    uint8_t value0f = self->c;
    uint8_t value0e = self->b;
    uint8_t value0d = self->a;
    float value08 = self->fMax;
    float value04 = self->fMin;

    arNewData.Data.fFadeInStart = 0;
    arNewData.Data.fFadeInEnd = 0;
    arNewData.Data.fFadeOutStart = value04;
    arNewData.Data.fFadeOutEnd = value08;
    arNewData.Data.ucFadeInCurveA[0] = 0;
    arNewData.Data.ucFadeInCurveA[1] = 0;
    arNewData.Data.ucFadeInCurveA[2] = 0;
    arNewData.Data.ucFadeInCurveA[3] = 0;
    arNewData.Data.ucFadeOutCurveA[0] = value0d;
    arNewData.Data.ucFadeOutCurveA[1] = value0e;
    arNewData.Data.ucFadeOutCurveA[2] = value0f;
    arNewData.Data.ucFadeOutCurveA[3] = value10;
}
}   // namespace f4m_1404c1560

// @f4 0x1404c15e0
// ConcreteFormFactory<BGSSoundOutput,135>::Create   tesform.h:210
namespace f4m_1404c15f0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7BGSSoundOutput@@6B@
extern const void* const DAT_142c92618[];
// src: RTTI vtable ??_7BGSSoundOutput@@6BBSISoundOutputModel@@@
extern const void* const DAT_142c92878[];

// BGSSoundOutput (src: RTTI), 0x50 bytes
struct BGSSoundOutput {
    const void* const* vtable;
    char unknown08[0x12];
    uint8_t field1a;
    char unknown1b[0x05];
    const void* const* vtableBSISoundOutputModel;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint16_t field48;
    char unknown4a[0x06];
};

// base class constructor
void TESForm_ctor(BGSSoundOutput* object);

// src: RTTI (allocates and constructs a BGSSoundOutput)
BGSSoundOutput* CreateBGSSoundOutput()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    BGSSoundOutput* object = static_cast<BGSSoundOutput*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(BGSSoundOutput), 0, false));
    if (object) {
        TESForm_ctor(object);
        object->field1a = 0x87;
        object->vtable = DAT_142c92618;
        object->vtableBSISoundOutputModel = DAT_142c92878;
        object->field28 = 0;
        object->field30 = 0;
        object->field38 = 0;
        object->field40 = 0;
        object->field48 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_1404c15f0

// @f4 0x1404c16b0
// ConcreteFormFactory<BGSSoundOutput,135>::GetFormID   tesform.h:219
namespace f4m_1404c16c0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundOutput factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundOutputFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x87);
}
}   // namespace f4m_1404c16c0

// @f4 0x1404c16c0
// ConcreteFormFactory<BGSSoundOutput,135>::GetFormName   tesform.h:215
namespace f4m_1404c16d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404c16d0

// @f4 0x1404c16d0
// ConcreteObjectFormFactory<BGSSoundOutput,135,98,8>::GetObjectCategory   tesform.h:235
namespace f4m_1404c16e0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundOutput factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundOutputFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1404c16e0

// @f4 0x1404c16e0
// ConcreteObjectFormFactory<BGSSoundOutput,135,98,8>::GetObjectName   tesform.h:233
namespace f4m_1404c16f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404c16f0

// @f4 0x1404c16f0
// ConcreteObjectFormFactory<BGSSoundOutput,135,98,8>::GetObjectType   tesform.h:234
namespace f4m_1404c1700 {
class BGSSoundOutput;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSSoundOutput, 135, 98, 8> {
public:
    virtual unsigned ConcreteObjectFormFactory_GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSSoundOutput, 135, 98, 8>::ConcreteObjectFormFactory_GetObjectType() const
{
    return 98;
}
}   // namespace f4m_1404c1700

// @f4 0x1404c1700
// BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1404c1710 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1404c1710

// @f4 0x1404c1710
// BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1404c1720 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1404c1720

// @f4 0x1404c1720
// BGSSoundOutput::SpeakerArrays::QArrayForChannel   bgssoundoutput.h:128
namespace f4m_1404c1730 {
uint64_t* BGSSoundOutput_SpeakerArrays_QArrayForChannel(uint64_t* base, uint32_t type, int index)
{
    int slot = 0;
    if (type == 2)
        slot = index + 1;
    return base + slot;
}
}   // namespace f4m_1404c1730

// @f4 0x1404c1740
// BGSSoundOutput::SpeakerArrays::QArrayIndexForChannel   bgssoundoutput.h:112
namespace f4m_1404c1750 {
// src: reasoned - returns the incremented value for selector two, otherwise zero.
unsigned int IncrementForSelectorTwo(const void*, unsigned int selector, unsigned int value)
{
    if (selector == 2)
        return value + 1;
    return 0;
}
}   // namespace f4m_1404c1750

// @f4 0x1404c1750
// BGSSoundOutput::QCanRumble   bgssoundoutput.h:211
namespace f4m_1404c1760 {
struct Flags
{
	char pad00[0x40];
	unsigned int uiFlags;
};

unsigned int BGSSoundOutput_QCanRumble(const Flags* apThis)
{
	return (apThis->uiFlags >> 1) & 0x1;
}
}   // namespace f4m_1404c1760

// @f4 0x1404c1760
// BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_1404c1770 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty()
{
    return flags == 0;
}
}   // namespace f4m_1404c1770

// @f4 0x1404c1770
// BGSSoundOutput::QHasSpeakerBias   bgssoundoutput.h:209
namespace f4m_1404c1780 {
struct Record_1404c1780
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned int unk40;
    unsigned int value;
};
bool BGSSoundOutput_QHasSpeakerBias(const Record_1404c1780* record)
{
    return record->value == 0x1u;
}
}   // namespace f4m_1404c1780

// @f4 0x1404c1780
// BGSSoundOutput::QPlayThroughController   bgssoundoutput.h:215
namespace f4m_1404c1790 {
struct Record_1404c1790
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned int flags;
};
unsigned char BGSSoundOutput_QPlayThroughController(const Record_1404c1790* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404c1790

// @f4 0x1404c1790
// BGSSoundOutput::QReverbSendLevel   bgssoundoutput.h:218
namespace f4m_1404c17a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
    uint8_t unk42;
    uint8_t unk43;
};

unsigned int BGSSoundOutput_QReverbSendLevel(UnkObject* self) {
    return self->unk43;
}
}   // namespace f4m_1404c17a0

// @f4 0x1404c17a0
// BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_1404c17b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1404c17b0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize(Owner_1404c17b0* p) { return p->value; }
}   // namespace f4m_1404c17b0

// @f4 0x1404c17b0
// BGSSoundOutput::QUseDoppler   bgssoundoutput.h:212
namespace f4m_1404c17c0 {
struct Flags
{
	char pad00[0x40];
	unsigned int uiFlags;
};

unsigned int BGSSoundOutput_QUseDoppler(const Flags* apThis)
{
	return (apThis->uiFlags >> 2) & 0x1;
}
}   // namespace f4m_1404c17c0

// @f4 0x1404c17c0
// BGSSoundOutput::QUseSoSDelay   bgssoundoutput.h:213
namespace f4m_1404c17d0 {
struct Flags
{
	char pad00[0x40];
	unsigned int uiFlags;
};

unsigned int BGSSoundOutput_QUseSoSDelay(const Flags* apThis)
{
	return (apThis->uiFlags >> 3) & 0x1;
}
}   // namespace f4m_1404c17d0

// @f4 0x1404c17e0
// BGSSoundOutput::QUsesHRTF   bgssoundoutput.h:208
namespace f4m_1404c17f0 {
// BGSSoundOutput_QUsesHRTF: whether the 32-bit value at +0x44 is zero.
// src: reasoned (name unknown)
struct Object_1404c17f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint32_t unk40;  // 40
    uint32_t value;  // 44

    bool BGSSoundOutput_QUsesHRTF();
};

bool Object_1404c17f0::BGSSoundOutput_QUsesHRTF()
{
    return value == 0;
}
}   // namespace f4m_1404c17f0

// @f4 0x1404c17f0
// BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1404c1800 {
struct QueueBlock
{
    unsigned char payload[0x100];
    QueueBlock* next;
};
struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);

struct BlockQueue
{
    void* allocator;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* last;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;

    void BSTObjectArena_RemoveHeadPage(bool release);
};

void BlockQueue::BSTObjectArena_RemoveHeadPage(bool release)
{
    QueueBlock* front = head;
    QueueBlock* next = front->next;
    if (front == last)
    {
        tailLink = &head;
        writeBlock = 0;
        readBlock = 0;
        last = 0;
    }
    else
        readBlock = next;

    if (release)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, front);
        head = next;
    }
    else
    {
        front->next = recycled;
        std::swap(head, next);
        recycled = next;
    }
}
}   // namespace f4m_1404c1800

// @f4 0x1404c1870
// BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1404c1880 {
struct PoolBlock_1404c1880
{
    void* items[32];
    PoolBlock_1404c1880* next;
};

struct BlockPool_1404c1880
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1404c1880** tailLink;
    PoolBlock_1404c1880* current;
    PoolBlock_1404c1880* freeList;
    void** cursor;
    PoolBlock_1404c1880* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_1404c1880* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_1404c1880* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1404c1880* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1404c1880*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_1404c1880));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1404c1880

// @f4 0x1429d0870
// `anonymous namespace'::`dynamic initializer for 'fAbsoluteMaxDistC''   bgssoundoutput.cpp:41
namespace f4m_1429d0880 {
extern float CELL_WIDTH_FLOAT;
extern float DAT_142c52e94;
extern float fAbsoluteMaxDistC_f;

void init_fAbsoluteMaxDistC()
{
	fAbsoluteMaxDistC_f = DAT_142c52e94 * CELL_WIDTH_FLOAT;
}
}   // namespace f4m_1429d0880

// @f4 0x1429d0890
// `anonymous namespace'::`dynamic initializer for 'sSoundOutputFactory''   bgssoundoutput.cpp:37
namespace f4m_1429d08a0 {
extern void* sSoundOutputFactory_f;
extern void* DAT_142c92958[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sSoundOutputFactory();
int atexit_f(void (*apFunc)());

void init_sSoundOutputFactory()
{
	IFormFactory_RegisterFormFactory(0x87, &sSoundOutputFactory_f);
	sSoundOutputFactory_f = DAT_142c92958;
	atexit_f(destroy_sSoundOutputFactory);
}
}   // namespace f4m_1429d08a0
