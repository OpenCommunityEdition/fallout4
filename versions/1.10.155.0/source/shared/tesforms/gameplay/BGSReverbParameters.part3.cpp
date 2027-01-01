#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include <stdlib.h>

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
