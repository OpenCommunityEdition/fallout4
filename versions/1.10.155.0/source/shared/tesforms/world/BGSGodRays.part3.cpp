#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140373950
// BGSGodRays::BGSGodRays   bgsgodrays.cpp:32
namespace f4m_140373960 {
// BGSGodRays_ctor: BGSGodRays constructor: builds the form base, then sets the default ray
// colours and parameters and the form type, and initialises the form.

class BGSGodRays
{
public:
    virtual ~BGSGodRays() {}

    BGSGodRays* BGSGodRays_ctor();
    void TESForm_ctor();
    void TESForm_InitializeData();

    unsigned char pad08[0x12];
    unsigned char formType;
    unsigned char pad1b[0x5];
    float params[15];
};

BGSGodRays* BGSGodRays::BGSGodRays_ctor()
{
    TESForm_ctor();
    this->BGSGodRays::~BGSGodRays();
    params[0] = 0.18f;
    params[1] = 0.46f;
    params[2] = 1.0f;
    params[3] = 1.0f;
    params[4] = 1.0f;
    params[5] = 1.0f;
    params[6] = 1.0f;
    params[7] = 0.5f;
    params[8] = 0.25f;
    params[9] = 1.0f;
    params[10] = 3.0f;
    params[11] = 2.0f;
    params[12] = 4.0f;
    params[13] = 0.0f;
    params[14] = 0.75f;
    formType = 0x9d;
    TESForm_InitializeData();
    return this;
}
}   // namespace f4m_140373960

// @f4 0x1403739f0
// BGSGodRays::~BGSGodRays   bgsgodrays.cpp:41
namespace f4m_140373a00 {
struct Member20
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
};
extern void* DAT_142c82c98[];
void BGSGodRays_GodRaysData_Clear(void* apThis);
void TESForm_dtor(Object* apThis);

void BGSGodRays_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c82c98;
	BGSGodRays_GodRaysData_Clear(&apThis->k20);
	TESForm_dtor(apThis);
}
}   // namespace f4m_140373a00

// @f4 0x140373a20
// BGSGodRays::Load   bgsgodrays.cpp:54
namespace f4m_140373a30 {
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
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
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
class BGSGodRays : public TESForm
{
public:
    // src: PC_PDB_2019 (size only)
    struct GodRaysData
    {
        uint8_t pad[0x40];
    };

    virtual bool Load(TESFile* file);

    GodRaysData Data;                       // 20 DATA
};

// src: PC_PDB_2019 (BGSGodRays::Load)
bool BGSGodRays::Load(TESFile* file)
{
    if (file->TESFile_GetTESForm() == 0x9d) {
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
            case CHUNK_DATA:
                file->GetChunkDataStructStream(Data);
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
    return false;
}
}   // namespace f4m_140373a30

// @f4 0x140373c00
// BGSGodRays::ClearData   bgsgodrays.cpp:47
namespace f4m_140373c10 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void BGSGodRays_GodRaysData_Clear(void*);

void BGSGodRays_ClearData(Object* apArg1)
{
    BGSGodRays_GodRaysData_Clear(&apArg1->m20);
}
}   // namespace f4m_140373c10

// @f4 0x140373c10
// BGSGodRays::GodRaysData::LoadFrom   bgsgodrays.cpp:89
namespace f4m_140373c20 {
struct RayColor {
    float red, green, blue;
};

struct GodRaysData {
    RayColor colorAir, colorBack, colorFwd;
    float intensity, scatterAir, scatterBack, scatterFwd, phaseBack, phaseFwd;
};

struct FormDataReader {
    unsigned char* buffer;
    unsigned size;
    const unsigned char* cursor;

    void Read(float& value) {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
        for (unsigned i = 0; i < sizeof(value); ++i) {
            bytes[i] = *cursor;
            ++cursor;
        }
    }

};

// src: RTTI BGSGodRays and the DATA subrecord layout
void ReadGodRaysData(GodRaysData* data, FormDataReader* reader)
{
    reader->Read(data->colorBack.red);
    reader->Read(data->colorBack.green);
    reader->Read(data->colorBack.blue);
    reader->Read(data->colorFwd.red);
    reader->Read(data->colorFwd.green);
    reader->Read(data->colorFwd.blue);
    reader->Read(data->intensity);
    reader->Read(data->scatterAir);
    reader->Read(data->scatterBack);
    reader->Read(data->scatterFwd);
    reader->Read(data->phaseBack);
    if (reader->size >= 56) {
        reader->Read(data->colorAir.red);
        reader->Read(data->colorAir.green);
        reader->Read(data->colorAir.blue);
    }
    if (reader->size >= 60)
        reader->Read(data->phaseFwd);
}
}   // namespace f4m_140373c20

// @f4 0x140374250
// BGSGodRays::`scalar deleting destructor'
namespace f4m_140374260 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c82c98[];
void BGSGodRays_GodRaysData_Clear(void* ptr);
void TESForm_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BGSGodRays_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142c82c98;
    BGSGodRays_GodRaysData_Clear(reinterpret_cast<uint8_t*>(self) + 32);
    TESForm_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140374260

// @f4 0x1403742c0
// BGSGodRays::GodRaysData::Clear   bgsgodrays.h:100
namespace f4m_1403742d0 {
extern "C" __declspec(dllimport) int memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct NiColor
{
    float r, g, b;
};

class BGSGodRays
{
public:
    struct GodRaysData
    {
        NiColor ColorAir;       // 0x00
        NiColor ColorBack;      // 0x0c
        NiColor ColorFwd;       // 0x18
        float Intensity;        // 0x24
        float ScatterAir;       // 0x28
        float ScatterBack;      // 0x2c
        float ScatterFwd;       // 0x30
        float PhaseBack;        // 0x34
        float PhaseFwd;         // 0x38

        void Clear();
    };
};

// src: PC_PDB_2019 0x1403742d0
void BGSGodRays::GodRaysData::Clear()
{
    GodRaysData defaults;
    defaults.ColorAir.r = 0.18f;
    defaults.ColorAir.g = 0.46f;
    defaults.ColorAir.b = 1.0f;
    defaults.ColorBack.r = 1.0f;
    defaults.ColorBack.g = 1.0f;
    defaults.ColorBack.b = 1.0f;
    defaults.ColorFwd.r = 1.0f;
    defaults.ColorFwd.g = 0.5f;
    defaults.ColorFwd.b = 0.25f;
    defaults.Intensity = 1.0f;
    defaults.ScatterAir = 3.0f;
    defaults.ScatterBack = 2.0f;
    defaults.ScatterFwd = 4.0f;
    defaults.PhaseBack = 0.0f;
    defaults.PhaseFwd = 0.75f;
    memcpy_s(this, sizeof(GodRaysData), &defaults, sizeof(GodRaysData));
}
}   // namespace f4m_1403742d0

// @f4 0x1429cab00
// `anonymous namespace'::`dynamic initializer for 'sGodRaysFactory''   bgsgodrays.cpp:27
namespace f4m_1429cab10 {
extern void* sGodRaysFactory_f;
extern void* DAT_142c82f48[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sGodRaysFactory();
int atexit_f(void (*apFunc)());

void init_sGodRaysFactory()
{
	IFormFactory_RegisterFormFactory(0x9d, &sGodRaysFactory_f);
	sGodRaysFactory_f = DAT_142c82f48;
	atexit_f(destroy_sGodRaysFactory);
}
}   // namespace f4m_1429cab10
