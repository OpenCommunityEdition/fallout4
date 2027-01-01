#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>

// @f4 0x14038e7d0
// BGSShaderParticleGeometryData::BGSShaderParticleGeometryData   bgsshaderparticlegeometrydata.cpp:31
namespace f4m_14038e7e0 {
// addr: 0x14038e7e0
// src: reasoned constructor of a particle geometry form through member constructors

extern "C" void TESForm_ctor(void *p);
extern "C" void BSTArrayHeapAllocator_ctor(void *p);
extern "C" void BSTArrayBase_ctor(void *p);
extern "C" void TESTexture_ctor(void *p);
extern "C" void BSFixedString_ctor(void *p);
extern "C" void BGSShaderParticleGeometryData_InitializeData(void *p);
extern "C" void *DAT_142c84378[];

struct Base_14038e7e0 {
  Base_14038e7e0() {
    TESForm_ctor(this);
    vptr = DAT_142c84378;
  }
  void *vptr;
  uint8_t pad08[0x12];
  uint8_t type;
  uint8_t pad1b[5];
};
struct M20_14038e7e0 {
  M20_14038e7e0() { BSTArrayHeapAllocator_ctor(this); }
  uint8_t d[0x10];
};
struct M30_14038e7e0 {
  M30_14038e7e0() { BSTArrayBase_ctor(this); }
  uint8_t d[8];
};
struct Array_14038e7e0 : M20_14038e7e0, M30_14038e7e0 {
};
struct M38_14038e7e0 {
  M38_14038e7e0() { TESTexture_ctor(this); }
  uint8_t d[0x10];
};
struct M48_14038e7e0 {
  M48_14038e7e0() { BSFixedString_ctor(this); }
  uint8_t d[8];
};

struct Obj_14038e7e0 : Base_14038e7e0 {
  Obj_14038e7e0();
  Array_14038e7e0 a;
  M38_14038e7e0 c;
  M48_14038e7e0 d;
};

Obj_14038e7e0::Obj_14038e7e0() {
  type = 0x3b;
  BGSShaderParticleGeometryData_InitializeData(this);
}
}   // namespace f4m_14038e7e0

// @f4 0x14038e830
// BGSShaderParticleGeometryData::~BGSShaderParticleGeometryData   bgsshaderparticlegeometrydata.cpp:41
namespace f4m_14038e840 {
struct ParticleProperties;
struct ParticleTexture;
struct ParticleTextureName
{
    const char* pooledString;
};
struct BGSShaderParticleGeometryData;

struct ParticlePropertyStorage
{
    ParticleProperties* entries;
    uint32_t capacity;
};

struct ParticlePropertyCount
{
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(ParticlePropertyStorage* storage);
void BSTArrayBase_dtor(ParticlePropertyCount* count);
void BSTArrayHeapAllocator_dtor(ParticlePropertyStorage* storage);
void TESTexture_dtor(ParticleTexture* texture);
void BSFixedString_dtor(ParticleTextureName* name);
void TESForm_dtor(BGSShaderParticleGeometryData* form);
extern void* const DAT_142c84378[];

struct ParticleTexture
{
    void* vtable;
    const char* path;
};

struct ParticlePropertyArray
{
    ParticlePropertyStorage storage;
    ParticlePropertyCount size;

    void Destroy()
    {
        if (storage.entries)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            size.count = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct BGSShaderParticleGeometryData
{
    void* const* vtable;
    void* file;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    ParticlePropertyArray properties;
    ParticleTexture texture;
    ParticleTextureName textureName;

    void BGSShaderParticleGeometryData_dtor();
};

void BGSShaderParticleGeometryData::BGSShaderParticleGeometryData_dtor()
{
    vtable = DAT_142c84378;
    BSFixedString_dtor(&textureName);
    TESTexture_dtor(&texture);
    properties.Destroy();
    return TESForm_dtor(this);
}
}   // namespace f4m_14038e840

// @f4 0x14038e8a0
// BGSShaderParticleGeometryData::Load   bgsshaderparticlegeometrydata.cpp:50
namespace f4m_14038e8b0 {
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
    CHUNK_ICON = 0x4E4F4349,
    CHUNK_MNAM = 0x4D414E4D,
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

// src: symbol map (BSTArray<SETTING_VALUE>::SetSize)
struct SettingArray
{
    bool BSTArray_SetSize(uint32_t size);                            // SetSize

    SETTING_VALUE* m_data;  // 00
    uint32_t m_capacity;    // 08
    uint32_t pad0c;
    uint32_t m_size;        // 10
};

// stand-in storage for a TESTexture temporary (constructor, LoadTextureChunk and destructor called explicitly)
struct TextureTemp
{
    void TESTexture_ctor();                                         // TESTexture::TESTexture
    void TESTexture_LoadTextureChunk(TESFile* file);                            // TESTexture::LoadTextureChunk
    void TESTexture_dtor();                                         // TESTexture::~TESTexture

    void* m_vtable;             // 00
    BSFixedString m_name;       // 08
};

// src: RTTI (BGSShaderParticleGeometryData)
class BGSShaderParticleGeometryData : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    SettingArray m_settings;    // 20 DATA
    uint8_t pad38[0x48 - 0x38];
    BSFixedString m_material;   // 48 MNAM
};

// src: symbol map (BGSShaderParticleGeometryData::Load)
bool BGSShaderParticleGeometryData::Load(TESFile* file)
{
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
        case CHUNK_DATA: {
            const uint32_t count = file->m_chunkSize / sizeof(SETTING_VALUE);
            if (m_settings.m_size < count)
                m_settings.BSTArray_SetSize(count);
            file->TESFile_GetChunkData_2(m_settings.m_data, count * sizeof(SETTING_VALUE));
            break;
        }
        case CHUNK_ICON: {
            TextureTemp texture;
            texture.TESTexture_ctor();
            texture.TESTexture_LoadTextureChunk(file);
            texture.TESTexture_dtor();
            break;
        }
        case CHUNK_MNAM:
            if (file->m_chunkSize) {
                ScrapBuffer buffer;
                buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
                char* name = buffer.m_data;
                file->TESFile_GetChunkData(name);
                const size_t length = strlen(name);
                if (length && name[0] == '\\') {
                    for (size_t i = 0; i < length; ++i)
                        name[i] = name[i + 1];
                }
                m_material = name;
                buffer.MemoryManager_AutoScrapBuffer_dtor();
            }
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
    if (m_settings.m_data[7].u <= 0)
        m_settings.m_data[7].u = 1;
    if (m_settings.m_data[8].u <= 0)
        m_settings.m_data[8].u = 1;
    if (m_settings.m_data[10].u <= 0)
        m_settings.m_data[10].u = 0x1000;
    if (m_settings.m_data[11].f <= 1.0f)
        m_settings.m_data[11].f = 1.0f;
    return true;
}
}   // namespace f4m_14038e8b0

// @f4 0x14038ebb0
// BGSShaderParticleGeometryData::InitializeData   bgsshaderparticlegeometrydata.cpp:121
namespace f4m_14038ebc0 {
// A chunk data entry is 8 bytes.  src: PDB 1.10.155
struct SettingValue {
    uint32_t value;
    uint32_t reserved;
};

// BSTArray<SETTING_VALUE, BSTArrayHeapAllocator> as laid out in the object.  src: PDB 1.10.155
struct SettingArray {
    SettingValue* pBuffer;   // +0x00
    uint32_t iAllocSize;     // +0x08
    uint32_t reserved;       // +0x0C
    uint32_t iSize;          // +0x10
};

struct BGSShaderParticleGeometryData {
    virtual void InitializeData(); // src: PC_PDB_2019 0x14038ebc0
    char placeholder[0x18];
    SettingArray Data;       // +0x20
};

// BSStringT<char, -1, DynamicMemoryManagementPol>.  src: PDB 1.10.155
struct TempString {
    char* pString;           // +0x00
    unsigned short sLen;     // +0x08
    unsigned short sMaxLen;  // +0x0A
};

extern "C" const char DAT_142c84690[];
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

extern "C" bool BSTArrayHeapAllocator_Allocate(void* pArray, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void* pArray, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
extern "C" void BSStringT_SPrintF(void* dst, const char* format, int value);
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, int zero);

void BGSShaderParticleGeometryData::InitializeData()
{
    uint32_t iSize = this->Data.iSize;
    SettingArray* pData = &this->Data;
    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (iSize == 12
        || pData->iAllocSize >= 12
        || (pData->iAllocSize == 0
            ? BSTArrayHeapAllocator_Allocate(pData, 12, 8)
            : BSTArrayHeapAllocator_Reallocate(pData, 12, iSize, 0, 0, 8)))
    {
        pData->iSize = 12;
    }

    int index = 0;
    uint64_t offset = 0;
    do
    {
        if (index == 10)
        {
            *(uint32_t*)((char*)pData->pBuffer + offset) = 4096;
        }
        else if ((uint32_t)index <= 6 || index == 11 || (uint32_t)(index - 7) <= 3)
        {
            *(uint32_t*)((char*)pData->pBuffer + offset) = 0;
        }
        else
        {
            TempString strtmp;
            strtmp.pString = nullptr;
            strtmp.sLen = 0;
            strtmp.sMaxLen = 0;
            BSStringT_SPrintF(&strtmp, DAT_142c84690, (int)index);
            char* pString = strtmp.pString;
            if (pString != nullptr)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, pString, 0);
                strtmp.pString = nullptr;
            }
        }
        ++index;
        offset += 8;
    } while (index < 12);
}
}   // namespace f4m_14038ebc0

// @f4 0x14038ece0
// BGSShaderParticleGeometryData::ClearData   bgsshaderparticlegeometrydata.cpp:143
namespace f4m_14038ecf0 {
// Clears a shader particle geometry form's data: frees its setting values.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// A BSTArray's layout over the shared headers: its heap block, then its element count.
struct SettingValueArray
{
    // Frees the heap block and empties the array.
    void FreeBlock()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI (BGSShaderParticleGeometryData)
class BGSShaderParticleGeometryData
{
public:
    void BGSShaderParticleGeometryData_ClearData();

    unsigned char unknown000[0x20];
    SettingValueArray data;
};

void BGSShaderParticleGeometryData::BGSShaderParticleGeometryData_ClearData()
{
    data.FreeBlock();
}
}   // namespace f4m_14038ecf0

// @f4 0x14038fc50
// BGSShaderParticleGeometryData::GetWindVector   bgsshaderparticlegeometrydata.cpp:403
namespace f4m_14038fc60 {
float cosf(float, float, float, float);
float sinf(float);

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

float BGSShaderParticleGeometryData_GetWindVector(float arg1, float arg2, uint64_t arg3)
{
    const float value61 = NiPoint3_ZERO;
    *reinterpret_cast<float*>(arg3) = value61;
    const float value291 = DAT_145c08da4;
    *reinterpret_cast<float*>(arg3 + 0x4) = value291;
    const float value551 = DAT_145c08da8;
    *reinterpret_cast<float*>(arg3 + 0x8) = value551;
    const float callResult691 = cosf(arg2, arg2, value551, value291);
    *reinterpret_cast<float*>(arg3) = (callResult691 * arg1);
    const float callResult851 = sinf(arg2);
    const float value991 = *reinterpret_cast<const float*>(arg3 + 0x8);
    *reinterpret_cast<float*>(arg3 + 0x4) = (callResult851 * arg1);
    *reinterpret_cast<float*>(arg3 + 0x8) = (arg1 * value991);
    return (callResult851 * arg1);
}
}   // namespace f4m_14038fc60

// @f4 0x14038fd70
// BSParticleShaderCubeEmitter::BSParticleShaderCubeEmitter   bsparticleshaderemitter.h:294
namespace f4m_14038fd80 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern const void* const DAT_142c84300[];

void BSParticleShaderEmitter_ctor(void* self);

struct Object_14038fd80
{
    float x;  
    float y;  
    float z;  
};

struct CubeEmitter_14038fd80
{
    const void* dispatch;          
    uint8_t unk08[0xf08];          
    Object_14038fd80 points[6];    
    uint64_t unkF58;               
    uint32_t unkF60;               
    float unkF64;                  
};

CubeEmitter_14038fd80* BSParticleShaderCubeEmitter_ctor(CubeEmitter_14038fd80* self)
{
    BSParticleShaderEmitter_ctor(self);
    self->dispatch = DAT_142c84300;

    for (int i = 0; i < 6; ++i)
    {
        self->points[i].x = NiPoint3_ZERO;
        self->points[i].y = DAT_145c08da4;
        self->points[i].z = DAT_145c08da8;
    }

    self->unkF58 = 0;
    self->unkF60 = 0;
    self->unkF64 = 1.0f;
    return self;
}
}   // namespace f4m_14038fd80

// @f4 0x14038fed0
// BSParticleShaderEmitter::BSParticleShaderEmitter   bsparticleshaderemitter.h:130
namespace f4m_14038fee0 {
extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct BSParticleShaderEmitterSlot {
    BSParticleShaderEmitterSlot()
        : f00(0.0f), f04(0.0f), f08(0.0f), f0c(0.0f), f10(0.0f), f14(0.0f), f18(0.0f), f1c(0.0f), f20(0.0f), f24(0.0f),
          f28(0.0f), f2c(0.0f) {}

    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
};

class BSParticleShaderEmitter : public NiRefObject {
public:
    enum EMITTER_TYPE {
        EMITTER_TYPE_0
    };

    virtual ~BSParticleShaderEmitter();

protected:
    BSParticleShaderEmitter(EMITTER_TYPE eType);

public:
    void* unk10;
    uint16_t usType;
    uint16_t unk1a;
    float unk1c;
    float unk20;
    float unk24;
    void* unk28;
    BSParticleShaderEmitterSlot slots[78];
};

// src: PC_PDB_2019 0x14038fee0
BSParticleShaderEmitter::BSParticleShaderEmitter(EMITTER_TYPE eType)
    : unk10(0), usType(static_cast<uint16_t>(eType)), unk1a(0), unk1c(1.0f), unk20(0.5f), unk24(1.0f), unk28(0) {}
}   // namespace f4m_14038fee0

// @f4 0x14038ff50
// BSParticleShaderRainEmitter::BSParticleShaderRainEmitter   bsparticleshaderemitter.h:323
namespace f4m_14038ff60 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142c84328[];
void BSParticleShaderCubeEmitter_ctor(Object*, unsigned int);

Object* BSParticleShaderRainEmitter_ctor(Object* apThis)
{
	BSParticleShaderCubeEmitter_ctor(apThis, 4);
	apThis->pVtable = DAT_142c84328;
	return apThis;
}
}   // namespace f4m_14038ff60

// @f4 0x14038ff80
// BSParticleShaderSnowEmitter::BSParticleShaderSnowEmitter   bsparticleshaderemitter.h:332
namespace f4m_14038ff90 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142c84350[];
void BSParticleShaderCubeEmitter_ctor(Object*, unsigned int);

Object* BSParticleShaderSnowEmitter_ctor(Object* apThis)
{
	BSParticleShaderCubeEmitter_ctor(apThis, 3);
	apThis->pVtable = DAT_142c84350;
	return apThis;
}
}   // namespace f4m_14038ff90

// @f4 0x1403901e0
// BSShaderData::~BSShaderData
namespace f4m_1403901f0 {
struct BSShaderData;
struct Object2;

struct BSShaderData
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x17];
    unsigned char m70; // +0x70
    uint8_t pad71[0x57];
    void* mc8; // +0xc8
    uint8_t padd0[0x8];
    int md8; // +0xd8
    uint8_t paddc[0x4];
    void* me0; // +0xe0
    uint8_t pade8[0x8];
    int mf0; // +0xf0
    uint8_t padf4[0x4];
    void* mf8; // +0xf8
    uint8_t pad100[0x8];
    int m108; // +0x108
    uint8_t pad10c[0x4];
    void* m110; // +0x110
    uint8_t pad118[0x8];
    int m120; // +0x120
    uint8_t pad124[0x4];
    void* m128; // +0x128
    uint8_t pad130[0x8];
    int m138; // +0x138
    uint8_t pad13c[0x94];
    Object2* m1d0; // +0x1d0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSFixedString_dtor(void*);

void BSShaderData_dtor(BSShaderData* apThis)
{
    if (apThis->m1d0 != 0)
    {
        Object2* value = apThis->m1d0;
        long count0 = _InterlockedDecrement((long*)&apThis->m1d0->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m128 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->m128);
        apThis->m138 = 0;
    }
    BSTArrayBase_dtor(&apThis->m138);
    BSTArrayHeapAllocator_dtor(&apThis->m128);
    if (apThis->m110 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->m110);
        apThis->m120 = 0;
    }
    BSTArrayBase_dtor(&apThis->m120);
    BSTArrayHeapAllocator_dtor(&apThis->m110);
    if (apThis->mf8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->mf8);
        apThis->m108 = 0;
    }
    BSTArrayBase_dtor(&apThis->m108);
    BSTArrayHeapAllocator_dtor(&apThis->mf8);
    if (apThis->me0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->me0);
        apThis->mf0 = 0;
    }
    BSTArrayBase_dtor(&apThis->mf0);
    BSTArrayHeapAllocator_dtor(&apThis->me0);
    if (apThis->mc8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->mc8);
        apThis->md8 = 0;
    }
    BSTArrayBase_dtor(&apThis->md8);
    BSTArrayHeapAllocator_dtor(&apThis->mc8);
    BSFixedString_dtor(&apThis->m70);
    BSFixedString_dtor(&apThis->m58);
}
}   // namespace f4m_1403901f0

// @f4 0x1403904a0
// BGSShaderParticleGeometryData::`scalar deleting destructor'
namespace f4m_1403904b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSShaderParticleGeometryData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSShaderParticleGeometryData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSShaderParticleGeometryData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403904b0

// @f4 0x140390500
// BSParticleShaderCubeEmitter::`scalar deleting destructor'
namespace f4m_140390510 {
struct MemoryManager;
class BSParticleShaderCubeEmitter;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSParticleShaderEmitter_dtor(BSParticleShaderCubeEmitter* emitter);

class BSParticleShaderCubeEmitter
{
public:
    BSParticleShaderCubeEmitter* BSParticleShaderCubeEmitter_scalar_deleting_destructor(uint32_t destructionFlags);
};

BSParticleShaderCubeEmitter* BSParticleShaderCubeEmitter::BSParticleShaderCubeEmitter_scalar_deleting_destructor(uint32_t destructionFlags)
{
    BSParticleShaderEmitter_dtor(this);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140390510

// @f4 0x140390560
// BSParticleShaderEmitter::`scalar deleting destructor'
namespace f4m_140390570 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSParticleShaderEmitter_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSParticleShaderEmitter_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSParticleShaderEmitter_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140390570

// @f4 0x1403905c0
// BSParticleShaderRainEmitter::`scalar deleting destructor'
namespace f4m_1403905d0 {
struct BSParticleShaderRainEmitter;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSParticleShaderEmitter_dtor(BSParticleShaderRainEmitter* emitter);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSParticleShaderRainEmitter* BSParticleShaderRainEmitter_scalar_deleting_destructor(BSParticleShaderRainEmitter* emitter, uint32_t deleteFlags)
{
    BSParticleShaderEmitter_dtor(emitter);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, emitter, false);
    }
    return emitter;
}
}   // namespace f4m_1403905d0

// @f4 0x140390620
// BSParticleShaderSnowEmitter::`scalar deleting destructor'
namespace f4m_140390630 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSParticleShaderEmitter_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSParticleShaderSnowEmitter_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSParticleShaderEmitter_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140390630

// @f4 0x1403907c0
// ConcreteFormFactory<BGSShaderParticleGeometryData,59>::Create   tesform.h:210
namespace f4m_1403907d0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1403907d0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1403907d0() throw() {}
};

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

void BSFixedString_ctor(BSFixedString_FUN_141b41e60* self) throw();

struct FixedStringDefault_1403907d0 : BSFixedString_FUN_141b41e60
{
    FixedStringDefault_1403907d0() throw() { BSFixedString_ctor(this); }
};

class Member_FUN_140169080
{
public:
    Member_FUN_140169080() throw();
    char pad[0x10];
};

// Stand-in for TESForm (src: RTTI); its constructor is TESForm_ctor.
class TESForm_FUN_140151e30
{
public:
    TESForm_FUN_140151e30() throw();
    virtual ~TESForm_FUN_140151e30();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void BGSShaderParticleGeometryData_InitializeData(void* self) throw();

// src: RTTI (class name)
class BGSShaderParticleGeometryData : public TESForm_FUN_140151e30
{
public:
    BGSShaderParticleGeometryData() throw()
    {
        formType = 0x3b;
        BGSShaderParticleGeometryData_InitializeData(this);
    }
    virtual ~BGSShaderParticleGeometryData();

    BSTArray_1403907d0<float> array;        // 0x20
    Member_FUN_140169080 member;            // 0x38
    FixedStringDefault_1403907d0 name;      // 0x48
};

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    virtual TESForm_FUN_140151e30* Create();
};

template <>
TESForm_FUN_140151e30* ConcreteFormFactory<BGSShaderParticleGeometryData, 0x3b>::Create()
{
    return new BGSShaderParticleGeometryData;
}
}   // namespace f4m_1403907d0

// @f4 0x140390920
// BGSShaderParticleGeometryData::IsFloatData   bgsshaderparticlegeometrydata.h:153
namespace f4m_140390930 {
// True for kinds 0 to 6 and for kind 11.
bool BGSShaderParticleGeometryData_IsFloatData(uint32_t kind)
{
    return kind <= 6 || kind == 11;
}
}   // namespace f4m_140390930

// @f4 0x140390930
// BGSShaderParticleGeometryData::IsUIntData   bgsshaderparticlegeometrydata.h:176
namespace f4m_140390940 {
// Reasoned: whether a value is in 7..10.
bool BGSShaderParticleGeometryData_IsUIntData(int32_t value)
{
    bool result = false;
    if (value >= 7 && value <= 10)
        result = true;
    return result;
}
}   // namespace f4m_140390940

// @f4 0x140390950
// BGSShaderParticleGeometryData::QDataF   bgsshaderparticlegeometrydata.h:81
namespace f4m_140390960 {
struct FUN_140390960_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: the value of entry i.
struct FUN_140390960_Table
{
    float BGSShaderParticleGeometryData_QDataF(uint32_t index) const;

    uint8_t              unk00[0x20];
    FUN_140390960_Entry* entries; // 0x20
};

float FUN_140390960_Table::BGSShaderParticleGeometryData_QDataF(uint32_t index) const
{
    return entries[index].value;
}
}   // namespace f4m_140390960

// @f4 0x140390960
// BGSShaderParticleGeometryData::QDataU   bgsshaderparticlegeometrydata.h:82
namespace f4m_140390970 {
// src: REASONED reads the indexed field from the referenced array.
uint32_t ReadDwordInIndexedArrayAt20Stride8(const uint32_t* const* fields, uint32_t index) {
    return fields[4][static_cast<size_t>(index) * 2];
}
}   // namespace f4m_140390970

// @f4 0x140390980
// BSParticleShaderCubeEmitter::QDensity   bsparticleshaderemitter.h:269
namespace f4m_140390990 {
float BSParticleShaderCubeEmitter_QDensity(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xf60);
}
}   // namespace f4m_140390990

// @f4 0x1403909a0
// BSParticleShaderCubeEmitter::QGravityVelocity   bsparticleshaderemitter.h:265
namespace f4m_1403909b0 {
struct Obj { char m_pad[1]; };
Obj* BSParticleShaderCubeEmitter_QGravityVelocity(Obj* self) { return (Obj*)((char*)self + 0xf4c); }
}   // namespace f4m_1403909b0

// @f4 0x1403909b0
// BSParticleShaderCubeEmitter::QOffsetVector   bsparticleshaderemitter.h:250
namespace f4m_1403909c0 {
struct Obj { char m_pad[1]; };
Obj* BSParticleShaderCubeEmitter_QOffsetVector(Obj* self) { return (Obj*)((char*)self + 0xf1c); }
}   // namespace f4m_1403909c0

// @f4 0x1403909c0
// BSParticleShaderCubeEmitter::QRotation   bsparticleshaderemitter.h:259
namespace f4m_1403909d0 {
float BSParticleShaderCubeEmitter_QRotation(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xf58);
}
}   // namespace f4m_1403909d0

// @f4 0x1403909d0
// BSParticleShaderCubeEmitter::QRotationVelocity   bsparticleshaderemitter.h:267
namespace f4m_1403909e0 {
float BSParticleShaderCubeEmitter_QRotationVelocity(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xf5c);
}
}   // namespace f4m_1403909e0

// @f4 0x1403909e0
// BSParticleShaderCubeEmitter::QWindVelocity   bsparticleshaderemitter.h:263
namespace f4m_1403909f0 {
struct Obj { char m_pad[1]; };
Obj* BSParticleShaderCubeEmitter_QWindVelocity(Obj* self) { return (Obj*)((char*)self + 0xf40); }
}   // namespace f4m_1403909f0

// @f4 0x1403909f0
// BSParticleShaderCubeEmitter::SetCameraOffsetVector   bsparticleshaderemitter.h:253
namespace f4m_140390a00 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF10And4ToF14And8ToF18(uint32_t* dest, const uint32_t* src) {
    dest[964] = src[0];
    dest[965] = src[1];
    dest[966] = src[2];
}
}   // namespace f4m_140390a00

// @f4 0x140390a10
// BSParticleShaderCubeEmitter::SetCompositeOffsetVector   bsparticleshaderemitter.h:255
namespace f4m_140390a20 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF28And4ToF2CAnd8ToF30(uint32_t* dest, const uint32_t* src) {
    dest[970] = src[0];
    dest[971] = src[1];
    dest[972] = src[2];
}
}   // namespace f4m_140390a20

// @f4 0x140390a30
// BGSShaderParticleGeometryData::SetData   bgsshaderparticlegeometrydata.h:85
namespace f4m_140390a40 {
struct Entry {
  uint32_t value;
  uint32_t unk04;
};

void BGSShaderParticleGeometryData_SetData(void *object, uint32_t index, uint32_t value) {
  char *bytes = static_cast<char *>(object);
  Entry *entries = *reinterpret_cast<Entry **>(bytes + 0x20);
  entries[index].value = value;
}
}   // namespace f4m_140390a40

// @f4 0x140390a40
// BGSShaderParticleGeometryData::SetData   bgsshaderparticlegeometrydata.h:84
namespace f4m_140390a50 {
struct FUN_140390a50_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: sets the value of entry i.
struct FUN_140390a50_Table
{
    void BGSShaderParticleGeometryData_SetData_2(uint32_t index, float value);

    uint8_t              unk00[0x20];
    FUN_140390a50_Entry* entries; // 0x20
};

void FUN_140390a50_Table::BGSShaderParticleGeometryData_SetData_2(uint32_t index, float value)
{
    entries[index].value = value;
}
}   // namespace f4m_140390a50

// @f4 0x140390a80
// BSParticleShaderCubeEmitter::SetEnvCubeSize   bsparticleshaderemitter.h:274
namespace f4m_140390a90 {
void BSParticleShaderCubeEmitter_SetEnvCubeSize(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xf64) = value;
}
}   // namespace f4m_140390a90

// @f4 0x140390a90
// BSParticleShaderCubeEmitter::SetFrameVelocityVector   bsparticleshaderemitter.h:257
namespace f4m_140390aa0 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF34And4ToF38And8ToF3C(uint32_t* dest, const uint32_t* src) {
    dest[973] = src[0];
    dest[974] = src[1];
    dest[975] = src[2];
}
}   // namespace f4m_140390aa0

// @f4 0x140390ab0
// BSParticleShaderCubeEmitter::SetGravityVelocity   bsparticleshaderemitter.h:266
namespace f4m_140390ac0 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF4CAnd4ToF50And8ToF54(uint32_t* dest, const uint32_t* src) {
    dest[979] = src[0];
    dest[980] = src[1];
    dest[981] = src[2];
}
}   // namespace f4m_140390ac0

// @f4 0x140390ad0
// BSParticleShaderCubeEmitter::SetInstanceOffset   bsparticleshaderemitter.h:272
namespace f4m_140390ae0 {
// src: reasoned name
struct Triple {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct Object {
    char unknown000[0xf68];
    Triple slots[1];

    void BSParticleShaderCubeEmitter_SetInstanceOffset(uint32_t index, const Triple* value);
};

// Stores the value in the slot.
void Object::BSParticleShaderCubeEmitter_SetInstanceOffset(uint32_t index, const Triple* value)
{
    slots[index] = *value;
}
}   // namespace f4m_140390ae0

// @f4 0x140390b00
// BSParticleShaderCubeEmitter::SetOffsetVector   bsparticleshaderemitter.h:251
namespace f4m_140390b10 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF1CAnd4ToF20And8ToF24(uint32_t* dest, const uint32_t* src) {
    dest[967] = src[0];
    dest[968] = src[1];
    dest[969] = src[2];
}
}   // namespace f4m_140390b10

// @f4 0x140390b20
// BSParticleShaderCubeEmitter::SetRotation   bsparticleshaderemitter.h:260
namespace f4m_140390b30 {
void BSParticleShaderCubeEmitter_SetRotation(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xf58) = value;
}
}   // namespace f4m_140390b30

// @f4 0x140390b30
// BSParticleShaderCubeEmitter::SetRotationVelocity   bsparticleshaderemitter.h:268
namespace f4m_140390b40 {
void BSParticleShaderCubeEmitter_SetRotationVelocity(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xf5c) = value;
}
}   // namespace f4m_140390b40

// @f4 0x1429cb0c0
// `anonymous namespace'::`dynamic initializer for 'sShaderPGFactory''   bgsshaderparticlegeometrydata.cpp:26
namespace f4m_1429cb0d0 {
extern void* sShaderPGFactory_f;
extern void* DAT_142c84628[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sShaderPGFactory();
int atexit_f(void (*apFunc)());

void init_sShaderPGFactory()
{
	IFormFactory_RegisterFormFactory(0x3b, &sShaderPGFactory_f);
	sShaderPGFactory_f = DAT_142c84628;
	atexit_f(destroy_sShaderPGFactory);
}
}   // namespace f4m_1429cb0d0

// @f4 0x142b68630
// `anonymous namespace'::`dynamic atexit destructor for 'sShaderPGFactory''
namespace f4m_142b68640 {
struct ShaderParticleGeometryFactory {
    const void* const* dispatch;
};

extern ShaderParticleGeometryFactory sShaderPGFactory_f;
extern const void* const DAT_142c845d8[];

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(ShaderParticleGeometryFactory* factory);

void destroy_sShaderPGFactory()
{
    const uint8_t shaderParticleGeometryFormType = 0x3b;
    sShaderPGFactory_f.dispatch = DAT_142c845d8;
    IFormFactory_UnregisterFormFactory(shaderParticleGeometryFormType);
    IFormFactory_dtor(&sShaderPGFactory_f);
}
}   // namespace f4m_142b68640
