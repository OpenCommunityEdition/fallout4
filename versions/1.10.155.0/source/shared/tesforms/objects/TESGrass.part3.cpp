#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14031a7a0
// TESGrass::TESGrass   tesgrass.cpp:37
namespace f4m_14031a7b0 {
// addr: 0x14031a7b0
// src: RTTI (TESGrass constructor)

extern void TESBoundObject_ctor(void* object);
extern void TESModel_ctor(void* model);
extern void* DAT_142c77488[];
extern void* DAT_142c77898[];

struct TESGrass_14031a7b0
{
    void* vtableTESBoundObject;         // 00
    uint8_t unk08[0x1a - 0x08];         // 08
    uint8_t formType;                   // 1a
    uint8_t unk1b[0x68 - 0x1b];         // 1b
    void* vtableTESModel;               // 68
    uint8_t unk70[0x98 - 0x70];         // 70
    uint8_t density;                    // 98
    uint8_t minSlopeDegrees;            // 99
    uint8_t maxSlopeDegrees;            // 9a
    uint8_t pad9b;                      // 9b
    uint16_t distanceFromWaterLevel;    // 9c
    uint16_t pad9e;                     // 9e
    uint32_t underwater;                // a0
    float positionRange;                // a4
    float heightRange;                  // a8
    float colorRange;                   // ac
    float wavePeriod;                   // b0
    uint8_t flags;                      // b4
};

TESGrass_14031a7b0* TESGrass_ctor(TESGrass_14031a7b0* self)
{
    TESBoundObject_ctor(self);
    TESModel_ctor(&self->vtableTESModel);
    self->vtableTESBoundObject = DAT_142c77488;
    self->vtableTESModel = DAT_142c77898;
    self->formType = 0x27;
    self->density = 30;
    self->minSlopeDegrees = 0;
    self->maxSlopeDegrees = 90;
    self->distanceFromWaterLevel = 0;
    self->underwater = 0;
    self->positionRange = 32.0f;
    self->heightRange = 0.2f;
    self->colorRange = 0.5f;
    self->wavePeriod = 10.0f;
    self->flags = 0;
    return self;
}
}   // namespace f4m_14031a7b0

// @f4 0x14031a9f0
// TESGrass::Load   tesgrass.cpp:174
namespace f4m_14031aa00 {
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
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b8];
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

    uint8_t pad08[0x20 - 0x08];
};

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class TESModel
{
public:
    virtual ~TESModel();
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

struct GrassData
{
    uint64_t m_values[4];
};

class TESGrass : public TESBoundObject, public TESModel
{
public:
    bool Load(TESFile* file);

    GrassData m_data;   // 98
};

// src: RTTI (TESGrass vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESGrass::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() != 0x27)
        return false;
    memset(&m_data, 0, sizeof(m_data));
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
            file->TESFile_GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_DATA:
            TESForm_LoadData(file, &m_data, sizeof(m_data));
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_MODL:
        case CHUNK_MODT:
            static_cast<TESModel*>(this)->TESModel_LoadModelChunk(file);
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
    return true;
}
}   // namespace f4m_14031aa00

// @f4 0x14031adf8
// ??_ETESGrass@@WGI@EAAPEAXI@Z
namespace f4m_14031ae08 {
struct TESGrassPrimaryBase_14031ae08 {
    virtual ~TESGrassPrimaryBase_14031ae08();
    char pad[0x60];
};

struct TESGrassSecondaryBase_14031ae08 {
    virtual ~TESGrassSecondaryBase_14031ae08();
};

class TESGrass : public TESGrassPrimaryBase_14031ae08, public TESGrassSecondaryBase_14031ae08 {
public:
    // src: RTTI 0x14031ae08
    virtual ~TESGrass();
};


template <class T>
void InstantiateVtable_14031ae08() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14031ae08<TESGrass>();
}   // namespace f4m_14031ae08

// @f4 0x1429c3dc0
// `anonymous namespace'::`dynamic initializer for 'sGrassFactory''   tesgrass.cpp:32
namespace f4m_1429c3dd0 {
extern void* sGrassFactory_f;
extern void* DAT_142c77958[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sGrassFactory();
int atexit_f(void (*apFunc)());

void init_sGrassFactory()
{
	IFormFactory_RegisterFormFactory(0x27, &sGrassFactory_f);
	sGrassFactory_f = DAT_142c77958;
	atexit_f(destroy_sGrassFactory);
}
}   // namespace f4m_1429c3dd0
